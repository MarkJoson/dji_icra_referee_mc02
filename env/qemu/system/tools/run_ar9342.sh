#!/usr/bin/env bash
# Boot the DJI RM-WIFI v2 kernel against the local AR9342 QEMU model.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$here/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
qemu="$here/../src/qemu-8.2.2/build/qemu-system-mips"
kernel="$here/../assets/kernels/kernel_spi3.elf"
flash="$here/../assets/spi_flash_16MiB.bin"
limit=0

usage() {
    echo "usage: $0 [--timeout seconds] [kernel command-line arguments...]" >&2
}

if [[ ${1:-} == --timeout ]]; then
    [[ $# -ge 2 ]] || { usage; exit 2; }
    limit=$2
    shift 2
fi

[[ -x $qemu && -f $kernel && -f $flash ]] || {
    echo "build qemu-system-mips and provide kernel_spi3.elf/spi_flash_16MiB.bin first" >&2
    exit 1
}

cmdline="board=DJI-RM-WIFI-v2 console=ttyS0,115200"
if (( $# )); then
    cmdline+=" $*"
fi

run=(env MC02_FLASH="$flash" "$qemu"
     -M ar9342 -cpu 74Kf -m 128M -L "$here/../rom"
     -kernel "$kernel" -append "$cmdline"
     -nographic -monitor none -serial stdio)

if (( limit )); then
    exec timeout "$limit" "${run[@]}"
else
    exec "${run[@]}"
fi
