#!/bin/bash
# Reproduce the stock-QEMU boot attempts for the MC02 kernel/U-Boot.
# Everything is local: qemu-system-mips and cross binutils live in
# tools/host/usr, ROM files in env/qemu/system/rom.  No sudo, no writes inside
# env/; generated images and logs go to build/env/qemu-user and logs/.
#
# Kernel raw base is 0x80060000 (uImage load/ep; Linux banner ref at
# 0x803285e4).  The older note claiming 0x80061000 is off by 0x1000.
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$HERE/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
AN=$MC02_ENV/analysis
OPT=$MC02_TOOLS/host/usr/bin
WORK=${WORK:-$MC02_BUILD_QEMU_USER/stock}
LOGS=${LOGS:-$MC02_LOGS/qemu-system}
mkdir -p "$WORK" "$LOGS"
export LD_LIBRARY_PATH=$MC02_TOOLS/host/usr/lib/x86_64-linux-gnu:$MC02_TOOLS/host/usr/share/qemu
QEMU=$OPT/qemu-system-mips
KERNEL_ELF=$WORK/kernel.elf
UBOOT_ELF=$WORK/uboot.elf
CMDLINE="board=DJI-RM-WIFI-v2 console=ttyS0,115200 root=/dev/mtdblock3 rootfstype=jffs2 mtdparts=spi0.0:128k(u-boot),64k(u-boot-env),1024k(kernel),15104k(rootfs),64k(art)"

wrap() { # raw base out
  local raw=$1 base=$2 out=$3
  $OPT/mips-linux-gnu-objcopy -I binary -O elf32-tradbigmips -B mips \
      --change-addresses "$base" "$raw" /tmp/wrap.o || exit 1
  sed "s/BASEADDR/$base/" "$HERE/wrap.lds" > /tmp/wrap.lds || exit 1
  $OPT/mips-linux-gnu-ld -T /tmp/wrap.lds -e _start /tmp/wrap.o -o "$out" || exit 1
}

wrap "$AN/kernel/vmlinux.bin" 0x80060000 "$KERNEL_ELF"
wrap "$AN/uboot/uboot.bin"    0x80010000 "$UBOOT_ELF"

run() { # name machine image append extra...
  local name=$1 machine=$2 img=$3 append=$4; shift 4
  timeout 10 "$QEMU" -M "$machine" -cpu 74Kf -m 128M -L "$HERE/../rom" \
      -monitor none -serial stdio -kernel "$img" -append "$append" "$@" \
      >"$LOGS/$name.serial" 2>&1
  echo "$name rc=$? bytes_on_serial=$(wc -c <"$LOGS/$name.serial")"
}

for m in malta mipssim; do
  run "kernel_${m}" "$m" "$KERNEL_ELF" "$CMDLINE" \
      -d in_asm,guest_errors -D "$LOGS/kernel_${m}.log"
  run "uboot_${m}" "$m" "$UBOOT_ELF" "" \
      -d int,guest_errors -D "$LOGS/uboot_${m}.log"
done
