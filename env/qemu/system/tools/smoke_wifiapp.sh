#!/usr/bin/env bash
# Start the unmodified wifiapp against the real kernel and JFFS2 rootfs.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$here/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
qemu="$here/../src/qemu-8.2.2/build/qemu-system-mips"
kernel="$here/../assets/kernels/kernel_spi3.elf"
flash="$here/../assets/spi_flash_16MiB.bin"
log=$(mktemp /tmp/mc02-wifiapp.XXXXXX.log)
fifo=$(mktemp -u /tmp/mc02-wifiapp.XXXXXX.in)
ppm=$(mktemp /tmp/mc02-wifiapp.XXXXXX.ppm)
qemu_pid=

cleanup() {
    [[ -n $qemu_pid ]] && kill "$qemu_pid" 2>/dev/null || true
    rm -f "$fifo" "$log" "$ppm"
}
trap cleanup EXIT

[[ -x $qemu && -f $kernel && -f $flash ]] || {
    echo "missing QEMU build or system images" >&2
    exit 1
}

mkfifo "$fifo"
# Keep the vendor rootfs read-only.  The normal boot scripts populate /dev at
# runtime; this focussed app regression does the same setup from init=/bin/sh
# so it can assert the actual MIPS process rather than depend on console login.
timeout 25 env MC02_FLASH="$flash" MC02_OLED_PPM="$ppm" "$qemu" -accel tcg \
    -M ar9342 -cpu 74Kf -m 128M -L "$here/../rom" \
    -kernel "$kernel" \
    -append 'board=DJI-RM-WIFI-v2 console=ttyS0,115200 init=/bin/sh' \
    -nographic -monitor none -serial stdio <"$fifo" >"$log" 2>&1 &
qemu_pid=$!
exec 3>"$fifo"

for _ in $(seq 1 200); do
    rg -qF 'Freeing unused kernel memory' "$log" && break
    sleep 0.1
done

if rg -qF 'Freeing unused kernel memory' "$log"; then
    printf '%s\n' \
        'mount -t proc proc /proc' \
        'mount -t sysfs sysfs /sys' \
        'mount -t tmpfs tmpfs /dev' \
        'mount -t tmpfs tmpfs /tmp' \
        'mdev -s' \
        'insmod /lib/modules/3.10.49/rm_debugfs.ko' \
        'insmod /lib/modules/3.10.49/rm_oled_driver.ko' \
        'insmod /lib/modules/3.10.49/rm_atsha204a_driver.ko' \
        'insmod /lib/modules/3.10.49/rm_ir_driver.ko' \
        'mdev -s' \
        '/usr/bin/wifiapp &' \
        'sleep 4' \
        'ps | grep [w]ifiapp' \
        'exit' >&3
fi
exec 3>&-

for _ in $(seq 1 100); do
    if rg -q -e '[0-9]+[[:space:]]+root.*[[:space:]]/usr/bin/wifiapp' "$log" &&
       [[ $(stat -c%s "$ppm" 2>/dev/null || true) -eq 24590 ]]; then
        kill "$qemu_pid" 2>/dev/null || true
        break
    fi
    sleep 0.1
done
wait "$qemu_pid" || true
qemu_pid=

if rg -q -e '[0-9]+[[:space:]]+root.*[[:space:]]/usr/bin/wifiapp' "$log" &&
   [[ $(stat -c%s "$ppm" 2>/dev/null || true) -eq 24590 ]]; then
    echo "wifiapp_system=PASS"
    exit 0
fi

tail -80 "$log" >&2
echo "wifiapp_system=FAIL" >&2
exit 1
