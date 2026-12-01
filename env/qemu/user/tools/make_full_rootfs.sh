#!/bin/bash
# make_full_rootfs.sh - deterministically build build/env/qemu-user/rootfs from the real
# JFFS2 dump ($MC02_FIRMWARE/rootfs_dump/20261130-175320) for the qemu-user loader harness.
#
# The dump's /dev entries are real device nodes with the device's rdev numbers
# (rm_oled 260:1, rm_atsha204a 261:1, rm_gpio_ir 98:0, ...).  mknod requires
# CAP_MKNOD, which an unprivileged user does not have on this filesystem even
# inside a user namespace, so the copy is performed inside a throwaway
# --privileged alpine container (same trick env/qemu/user/tools/make_rootfs.sh uses).
#
# Additions on top of the dump (all inside the copy):
#   /proc /sys /tmp /root/corefile /run /out          runtime dirs
#   /sys/kernel/debug/rm_debugfs/reg/host_mode=0      rm_debugfs realism
#   /sys/class/gpio/{export,unexport,gpio{11,12,14,16}/{direction,value,edge}}
#   /art/{art.ko,nart.out,remmoveko.sh}               recovered JFFS2 /art dir
#   /dev/caldata  regular read-only copy of mtd4 ART  (probeable, no mtdblock)
#   /qemu/qemu-mips + x86_64 glibc deps + binfmt interp symlink
#   /stub/, /out/                                      LD_PRELOAD + host drop dir
#   /tmp mode 1777, host uid ownership so guest can write config files
#
# Serial devices (/dev/ttyATH0, /dev/ttyGS0) are relinked per run by
# env/qemu/user/qemu_full.sh; this script leaves the dumped nodes in place (they are
# masked by bwrap --dev in the harness anyway).
#
# No sudo.  Only writes $MC02_BUILD_QEMU_USER/rootfs and transient docker state.
set -euo pipefail

MC02_ROOT=$(cd -- "$(dirname -- "$0")/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
DUMP=$MC02_FIRMWARE/rootfs_dump/20261130-175320
ART_SRC=$MC02_FIRMWARE/rootfs_recovered/art
ART_BIN=$MC02_FIRMWARE/device_flash/20261201-041652/04_mtd4_art.bin
OUT=$MC02_BUILD_QEMU_USER/rootfs

[ -d "$DUMP" ] || { echo "ERROR: dump missing: $DUMP" >&2; exit 1; }
[ -d "$ART_SRC" ] || { echo "ERROR: recovered /art missing: $ART_SRC" >&2; exit 1; }
[ -f "$ART_BIN" ] || { echo "ERROR: mtd4 ART missing: $ART_BIN" >&2; exit 1; }
case $OUT in */build/env/qemu-user/rootfs) ;; *) echo "ERROR: odd OUT=$OUT" >&2; exit 1 ;; esac

say() { printf '%s\n' "$*"; }
step() { printf '\n== %s ==\n' "$*"; }

step "make_full_rootfs $(date -u +%Y-%m-%dT%H:%M:%SZ)"
say "dump: $DUMP"
say "out:  $OUT"

step "clean previous tree"
if [ -d "$OUT" ]; then
  find "$OUT" -type d -exec chmod u+w {} + 2>/dev/null || true
  rm -rf -- "$OUT"
fi
mkdir -p -- "$OUT"

step "privileged container copy (device nodes, unreadable armor_cpuid)"
command -v docker >/dev/null || { echo "ERROR: docker required for mknod copy" >&2; exit 1; }
docker info >/dev/null 2>&1 || { echo "ERROR: docker daemon unreachable" >&2; exit 1; }
timeout 300 docker run --rm --privileged -v "$DUMP":/src:ro -v "$OUT":/dst alpine sh -c '
  set -eu
  cp -a /src/. /dst/
  # Guest runs as the invoking host user (uid 1000); give it ownership so the
  # loader/wifiapp can update config files and /tmp.
  chown -R 1000:1000 /dst
  chmod -R a+rX /dst
  find /dst/dev \( -type c -o -type b \) -exec chmod 666 {} +
'
say "copied $(find "$OUT" -xdev | wc -l) entries"
# The device root tree is read-only (555); the harness needs writable runtime
# dirs and config files, so grant the invoking user write.
chmod -R u+w -- "$OUT"

step "runtime dirs and realism files"
mkdir -p -- "$OUT"/{proc,sys,tmp,root/corefile,run,out,stub,st,art,qemu}
mkdir -p -- "$OUT"/lib64 "$OUT"/lib/x86_64-linux-gnu "$OUT"/usr/libexec/qemu-binfmt
mkdir -p -- "$OUT"/sys/kernel/debug/rm_debugfs/reg
mkdir -p -- "$OUT"/sys/class/gpio
chmod 1777 -- "$OUT/tmp"
printf '0\n' >"$OUT/sys/kernel/debug/rm_debugfs/reg/host_mode"

# GPIO keys the real wifiapp exports (11,12,14,16, all inputs) plus the
# class attributes it reads/writes.  Values default to 1 (not pressed).
: >"$OUT/sys/class/gpio/export"
: >"$OUT/sys/class/gpio/unexport"
for gp in 11 12 14 16; do
  d=$OUT/sys/class/gpio/gpio$gp
  mkdir -p -- "$d"
  printf 'in\n' >"$d/direction"
  printf 'none\n' >"$d/edge"
  printf '1\n' >"$d/value"
done

# Recovered /art directory (receiver skipped it; extracted from mtd3).
cp -a -- "$ART_SRC"/. "$OUT/art/"
chmod 755 -- "$OUT/art/nart.out" "$OUT/art/remmoveko.sh" 2>/dev/null || true

# /dev/caldata: dump has an mtdblock node (31:4) which the host lacks; replace
# with a plain read-only copy of the ART partition so nart.out can probe it.
rm -f -- "$OUT/dev/caldata"
cp -- "$ART_BIN" "$OUT/dev/caldata"
chmod 444 -- "$OUT/dev/caldata"

step "fake iwinfo (no nl80211 under qemu; drives WIFI conn-state gate)"
cat >"$OUT/usr/bin/iwinfo" <<'IWI'
#!/bin/sh
cat <<'OUT'
wlan0     Link aa bb cc 7/70
          Signal: -40 dBm
          wlan0 SSID: RM-STU
          Bit Rate: 54.0 MBit/s
OUT
IWI
chmod 755 -- "$OUT/usr/bin/iwinfo"
say "fake iwinfo installed (Link 7/70, Signal -40, SSID RM-STU, 54.0 MBit/s)"

step "retarget loader status pushes to loopback (qemu-user has no slirp)"
# Same-length binary patch: "192.168.1.2\0" -> "127.0.0.1\0\0".  The trailing
# NUL keeps every later string-table offset stable.  md5 verification in the
# loader only covers wifiapp, so the loader copy may be patched.
perl -pi -e 's/192\.168\.1\.2\x00/127.0.0.1\x00\x00\x00/g' "$OUT/usr/bin/rm_deamon"
n=$(grep -a -c '127\.0\.0\.1' "$OUT/usr/bin/rm_deamon" || true)
[ "$n" -ge 1 ] || { echo "ERROR: loopback patch failed" >&2; exit 1; }
say "patched $n status-destination literal(s)"

step "host-side qemu + x86_64 loader deps (chroot/bwrap runs a host qemu)"
cp /usr/bin/qemu-mips "$OUT/qemu/qemu-mips"
# NOTE: no /usr/bin/qemu-mips symlink here: the harness binds the real host
# binary over that path and bubblewrap refuses to bind over a dangling symlink.
for lib in libc.so.6 libm.so.6 libglib-2.0.so.0 libpcre2-8.so.0 libgcc_s.so.1; do
  cp -L "/lib/x86_64-linux-gnu/$lib" "$OUT/lib/x86_64-linux-gnu/$lib"
done
cp -L /lib64/ld-linux-x86-64.so.2 "$OUT/lib64/ld-linux-x86-64.so.2"

# Mirror the host's registered binfmt interpreter path into the root so guest
# execve() of MIPS children resolves inside the sandbox.
INTERP=$(sed -n 's/^interpreter //p' /proc/sys/fs/binfmt_misc/qemu-mips 2>/dev/null || true)
if [ -n "${INTERP:-}" ]; then
  mkdir -p -- "$OUT$(dirname "$INTERP")"
  ln -sfn /qemu/qemu-mips "$OUT$INTERP"
  say "binfmt interpreter mirrored: $INTERP -> /qemu/qemu-mips"
else
  say "WARN: /proc/sys/fs/binfmt_misc/qemu-mips missing; guest exec needs it"
fi

step "verify"
[ -e "$OUT/usr/bin/rm_deamon" ] && [ -e "$OUT/usr/bin/wifiapp" ]
cmp -s "$OUT/usr/bin/wifiapp" "$DUMP/usr/bin/wifiapp" || { echo "wifiapp differs" >&2; exit 1; }
[ "$(md5sum "$OUT/usr/bin/wifiapp" | cut -d' ' -f1)" = "$(cat "$OUT/etc/robomaster/config/appmd5")" ] \
  || { echo "ERROR: appmd5 mismatch after copy" >&2; exit 1; }
[ -s "$OUT/dev/caldata" ]
[ -x "$OUT/art/nart.out" ]
say "rm_deamon/wifiapp present, wifiapp md5 == appmd5"
say "art: $(ls "$OUT/art" | tr '\n' ' ')"
say "dev nodes: $(find "$OUT/dev" -maxdepth 1 \( -type c -o -type b \) | wc -l), caldata $(stat -c %s "$OUT/dev/caldata") B"
step "done: $OUT"
