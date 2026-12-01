#!/usr/bin/env bash
# Measure boot through execution of a real executable from the JFFS2 rootfs.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$here/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
qemu="$here/../src/qemu-8.2.2/build/qemu-system-mips"
kernel="$here/../assets/kernels/kernel_spi3.elf"
flash="$here/../assets/spi_flash_16MiB.bin"
tb_size=
limit=120

usage() {
    echo "usage: $0 [--tb-size MiB] [--timeout seconds]" >&2
}

while (( $# )); do
    case $1 in
    --tb-size) tb_size=${2:?missing MiB value}; shift 2 ;;
    --timeout) limit=${2:?missing timeout}; shift 2 ;;
    *) usage; exit 2 ;;
    esac
done

[[ -x $qemu && -f $kernel && -f $flash ]] || {
    echo "missing QEMU build or system images" >&2
    exit 1
}

accel=tcg
[[ -z $tb_size ]] || accel="tcg,tb-size=$tb_size"
log=$(mktemp /tmp/mc02-userland.XXXXXX.log)
start_ns=$(date +%s%N)

env MC02_FLASH="$flash" "$qemu" -accel "$accel" \
    -M ar9342 -cpu 74Kf -m 128M -L "$here/../rom" \
    -kernel "$kernel" \
    -append 'board=DJI-RM-WIFI-v2 console=ttyS0,115200 init=/bin/true' \
    -nographic -monitor none -serial stdio >"$log" 2>&1 &
pid=$!

while kill -0 "$pid" 2>/dev/null; do
    if rg -qF 'Kernel panic - not syncing: Attempted to kill init!' "$log"; then
        end_ns=$(date +%s%N)
        kill -INT "$pid" 2>/dev/null || true
        wait "$pid" || true
        printf 'userland_exec_ms=%d accel=%s\n' \
            "$(((end_ns - start_ns) / 1000000))" "$accel"
        exit 0
    fi
    if (( ($(date +%s) - start_ns / 1000000000) >= limit )); then
        break
    fi
    sleep 0.1
done

kill -INT "$pid" 2>/dev/null || true
wait "$pid" || true
tail -40 "$log" >&2
echo "userland execution did not complete within ${limit}s" >&2
exit 1
