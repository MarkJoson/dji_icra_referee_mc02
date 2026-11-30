#!/bin/bash
# qemu smoke: boot -> threads/domain socket/binds -> inject 0x5A frames -> parse+reply
set -u
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
LOG=build/qemu_smoke.log
MAP=/tmp/ffffmap.so
[ -x "$MAP" ] || gcc -shared -fPIC -o "$MAP" scripts/hostmap.c
rm -f "$LOG" /tmp/rm_deamon.client /tmp/rm_deamon.server
RM_QUIET=1 RM_STAY=1 RM_WIFI=1 LD_PRELOAD="$MAP" \
  qemu-mips -B 0x10000 -L rootfs -strace build/wifiapp_rel.elf >"$LOG" 2>&1 &
PID=$!
trap 'kill $PID 2>/dev/null' EXIT
ok=0
for i in $(seq 1 200); do
  grep -q "bind(.*htons(60000)" "$LOG" && { ok=1; break; }
  kill -0 $PID 2>/dev/null || break
  sleep 0.1
done
[ $ok = 1 ] || { echo "FAIL: no 60000 bind"; exit 1; }
sleep 1
TH=$(ls /proc/$PID/task 2>/dev/null | wc -l)
python3 -I scripts/feed_frame.py 60000 || exit 1
sleep 2
RECV=$(grep -ac "recvfrom(6" "$LOG")
SEND=$(grep -ac "sendto(6" "$LOG")
BAD=$(grep -ac "badpc=" "$LOG")
UNC=$(grep -ac "uncaught target signal" "$LOG")
SOCK=$([ -S /tmp/rm_deamon.client ] && echo yes || echo no)
echo "threads=$TH recvfrom=$RECV sendto=$SEND badpc=$BAD uncaught=$UNC domsock=$SOCK"
[ "$RECV" -ge 1 ] && [ "$SEND" -ge 1 ] && [ "$BAD" -eq 0 ] && [ "$UNC" -eq 0 ] && [ "$TH" -ge 10 ] && [ "$SOCK" = yes ] || { echo FAIL; exit 1; }
echo "SMOKE OK"
