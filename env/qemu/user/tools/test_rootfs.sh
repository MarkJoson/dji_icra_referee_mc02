#!/bin/bash
# T5 gate: rebuild the qemu rootfs from scratch, check dev stubs and run the
# 0x5A smoke on it.
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOTFS=$MC02_ENV/qemu/user/min_rootfs
LOG=$MC02_BUILD_QEMU_USER/rootfs_test.log
: >"$LOG"
exec > >(tee -a "$LOG") 2>&1
LOG_OVERRIDE=/tmp/mkrootfs.gate.log LOG=/tmp/mkrootfs.gate.log bash "$(dirname "$0")/make_rootfs.sh"
for f in lib/libc.so.0 dev/ttyATH0 dev/ttyGS0 dev/rm_gpio_ir etc/TZ; do
  [ -e "$ROOTFS/$f" ] || { echo "missing $ROOTFS/$f"; exit 1; }
done
[ -p "$ROOTFS/dev/rm_gpio_ir" ] || { echo "rm_gpio_ir is not a fifo"; exit 1; }
[ "$(readlink "$ROOTFS/dev/ttyGS0")" = /dev/pts/7 ] || [ -n "$(readlink "$ROOTFS/dev/ttyGS0")" ]
bash "$MC02_ROOT/env/qemu/user/qemu_smoke.sh"
echo "ROOTFS TEST OK"
