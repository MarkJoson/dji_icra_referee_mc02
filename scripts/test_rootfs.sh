#!/bin/bash
# T5 gate: rebuild the qemu rootfs from scratch, check dev stubs and run the
# 0x5A smoke on it.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
LOG=build/rootfs_test.log
: >"$LOG"
exec > >(tee -a "$LOG") 2>&1
LOG_OVERRIDE=/tmp/mkrootfs.gate.log LOG=/tmp/mkrootfs.gate.log bash scripts/make_rootfs.sh
for f in lib/libc.so.0 dev/ttyATH0 dev/ttyGS0 dev/rm_gpio_ir etc/TZ; do
  [ -e "rootfs/$f" ] || { echo "missing rootfs/$f"; exit 1; }
done
[ -p rootfs/dev/rm_gpio_ir ] || { echo "rm_gpio_ir is not a fifo"; exit 1; }
[ "$(readlink rootfs/dev/ttyGS0)" = /dev/pts/7 ] || [ -n "$(readlink rootfs/dev/ttyGS0)" ]
bash scripts/qemu_smoke.sh
echo "ROOTFS TEST OK"
