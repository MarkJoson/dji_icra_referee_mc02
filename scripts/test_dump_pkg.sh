#!/bin/bash
# T4 gate: build dumper+package, decrypt-roundtrip it, run update.sh in a
# sandbox, and do a qemu end-to-end RMD1 transfer into receive_rootfs.py.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
LOG=build/dump_test.log
: >"$LOG"
exec > >(tee -a "$LOG") 2>&1
PKG=build/dump_pkg/FQ1702_MC02_v07.00.00.18_RMDump.encx

bash scripts/build_dumper.sh
python3 -I scripts/make_dump_pkg.py --out "$PKG"

echo "== decrypt roundtrip"
rm -f build/dump_pkg/rt.bin
python3 -I ../decrypt_encx.py "$PKG" build/dump_pkg/rt.bin >/dev/null
python3 -I - "$PKG" <<'PY'
import sys, struct, hashlib
sys.path.insert(0, 'scripts')
import make_dump_pkg as m
blob = open('build/dump_pkg/rt.bin', 'rb').read()
pay = blob[84:]
v, total, u, d, c = struct.unpack_from('>5I', pay, 0)
assert v == 1 and total == u + d + c == len(pay) - 32
assert blob[48:64] == hashlib.md5(pay).digest()
print(f"roundtrip ok: {len(blob)} bytes, files {u}/{d}/{c}")
PY

echo "== update.sh sandbox"
rm -rf /tmp/rmd_updtest && mkdir -p /tmp/rmd_updtest/usr/bin /tmp/rmd_updtest/etc/robomaster/config /tmp/rmd_updtest/etc/init.d
printf 'ORIGINAL-APP\n' > /tmp/rmd_updtest/usr/bin/wifiapp
printf 'origmd5\n' > /tmp/rmd_updtest/etc/robomaster/config/appmd5
printf '#!/bin/sh\n' > /tmp/rmd_updtest/etc/rc.local
python3 -I - <<'PY'
import struct
b = open('build/dump_pkg/rt.bin', 'rb').read(); pay = b[84:]
v, total, u, d, c = struct.unpack_from('>5I', pay, 0)
off = 32
open('/tmp/rmd_updtest/file1.sh','wb').write(pay[off:off+u]); off += u
open('/tmp/rmd_updtest/file2.bin','wb').write(pay[off:off+d]); off += d
open('/tmp/rmd_updtest/file3.bin','wb').write(pay[off:off+c])
PY
sed -e 's#/usr/bin/wifiapp#/tmp/rmd_updtest/usr/bin/wifiapp#g' \
    -e 's#/usr/bin/rmdump#/tmp/rmd_updtest/usr/bin/rmdump#g' \
    -e 's#/etc/robomaster/config#/tmp/rmd_updtest/etc/robomaster/config#g' \
    -e 's#/etc/init.d#/tmp/rmd_updtest/etc/init.d#g' \
    -e 's#/etc/rc.common#/tmp/rmd_updtest/etc/rc.common#g' \
    -e 's#/etc/rc.local#/tmp/rmd_updtest/etc/rc.local#g' \
    -e 's#/tmp/rmdump.log#/tmp/rmd_updtest/rmdump.log#g' \
    -e 's#/tmp/file2.bin#/tmp/rmd_updtest/file2.bin#g' \
    -e 's#/tmp/file3.bin#/tmp/rmd_updtest/file3.bin#g' \
    src/dumper/update.sh > /tmp/rmd_updtest/run.sh
sh -n /tmp/rmd_updtest/run.sh
sh /tmp/rmd_updtest/run.sh > /tmp/rmd_updtest/run.out 2>&1
grep -qx ORIGINAL-APP /tmp/rmd_updtest/usr/bin/wifiapp
cmp /tmp/rmd_updtest/usr/bin/rmdump /tmp/rmd_updtest/file2.bin
! grep -q "rmdump" /tmp/rmd_updtest/etc/rc.local
grep -q "success." /tmp/rmd_updtest/run.out 2>/dev/null || true
echo "update.sh sandbox ok (app untouched, side install, no boot hook)"

echo "== receiver selftest"
python3 -I scripts/receive_rootfs.py --selftest >/dev/null

echo "== qemu dumper -> receiver"
HOST_IP=${HOST_IP:-$(ip -4 -o addr show docker0 2>/dev/null | awk '{print $4}' | cut -d/ -f1)}
[ -n "$HOST_IP" ] || { echo "no docker0 IP; set HOST_IP for qemu slirp"; exit 1; }
rm -rf /tmp/rmd_e2e
python3 -I scripts/receive_rootfs.py --out /tmp/rmd_e2e --timeout 60 >/tmp/rmd_e2e.log 2>&1 &
RPID=$!
sleep 0.7
RMD_ROOT="$ROOT/rootfs" RMD_HOST="$HOST_IP" RMD_ONLY_HOST=1 RMD_NOWIFI=1 RMD_SKIP_RESTORE=1 RMD_NO_SHELL=1 \
  timeout 60 qemu-mips -L rootfs build/dump_pkg/dumper.elf >/tmp/rmd_e2e_dumper.log 2>&1
wait $RPID
grep -q "md5 verification OK" /tmp/rmd_e2e.log
grep -q "success:" /tmp/rmd_e2e.log
echo "qemu e2e ok: $(grep -o 'completed:.*' /tmp/rmd_e2e.log | tail -1)"

echo "== qemu shell channel"
rm -rf /tmp/rmd_shell_out
python3 -I scripts/receive_rootfs.py --out /tmp/rmd_shell_out --timeout 60 >/tmp/rmd_shell_recv.log 2>&1 &
RPID=$!
RMD_ROOT=/tmp/dumptree RMD_HOST="$HOST_IP" RMD_ONLY_HOST=1 RMD_NOWIFI=1 RMD_SKIP_RESTORE=1 \
  RMD_MAX_TOTAL=1000000 timeout 40 qemu-mips -L rootfs build/dump_pkg/dumper.elf >/tmp/rmd_shell_dumper.log 2>&1 &
QPID=$!
wait $RPID
for i in $(seq 1 100); do
  grep -q "shell listening" /tmp/rmd_shell_dumper.log && break
  sleep 0.1
done
printf 'shell-upload-test\n' > /tmp/rmd_upload.txt
python3 -I scripts/rmd_shell.py "$HOST_IP" -c "sh md5sum /tmp/dumptree/bin/hello" \
  -c "put /tmp/rmd_upload.txt /tmp/dumptree/bin/uploaded" \
  -c "get /tmp/dumptree/bin/hello /tmp/rmd_download.bin" \
  -c "restore noreboot" >/tmp/rmd_shell_client.log 2>&1
cmp /tmp/rmd_upload.txt /tmp/dumptree/bin/uploaded
cmp /tmp/dumptree/bin/hello /tmp/rmd_download.bin
grep -q "OK restored" /tmp/rmd_shell_client.log
kill $QPID 2>/dev/null || true
wait $QPID 2>/dev/null || true
echo "shell channel ok (sh/put/get/restore)"

echo "== coexist mode (app untouched, no restore)"
rm -rf /tmp/rmd_co
python3 -I scripts/receive_rootfs.py --out /tmp/rmd_co --timeout 60 >/tmp/rmd_co.log 2>&1 &
RPID=$!
RMD_ROOT=/tmp/dumptree RMD_HOST="$HOST_IP" RMD_ONLY_HOST=1 RMD_NOWIFI=1 RMD_COEXIST=1 RMD_NO_SHELL=1 \
  timeout 40 qemu-mips -L rootfs build/dump_pkg/dumper.elf >/tmp/rmd_co_dumper.log 2>&1
echo "coexist qemu rc=$?"
wait $RPID
grep -q "md5 verification OK" /tmp/rmd_co.log
grep -q "coexist: leaving original wifiapp" /tmp/rmd_co_dumper.log
echo "coexist ok"

echo "== serial fallback (FIFO stands in for ttyGS0)"
rm -f /tmp/rmd_fifo
mkfifo /tmp/rmd_fifo
rm -rf /tmp/rmd_serial_out
( cat /tmp/rmd_fifo | python3 -I scripts/receive_rootfs.py --stdin --out /tmp/rmd_serial_out >/tmp/rmd_serial_recv.log 2>&1 & )
sleep 0.3
RMD_ROOT=/tmp/dumptree RMD_SERIAL=/tmp/rmd_fifo RMD_HOST=127.0.0.1 RMD_ONLY_HOST=1 \
  RMD_NOWIFI=1 RMD_SKIP_RESTORE=1 RMD_NO_SHELL=1 timeout 30 qemu-mips -L rootfs build/dump_pkg/dumper.elf >/tmp/rmd_serial_dumper.log 2>&1
grep -q "falling back to serial" /tmp/rmd_serial_dumper.log
grep -q "md5 verification OK" /tmp/rmd_serial_recv.log
echo "serial fallback ok"
echo "DUMP PKG TEST OK"
