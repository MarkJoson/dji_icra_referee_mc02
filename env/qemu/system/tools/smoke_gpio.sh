#!/usr/bin/env bash
# Bare-metal regression for the AR934x GPIO data path and OLED bit-bang bus.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$here/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
qemu="$here/../src/qemu-8.2.2/build/qemu-system-mips"
cc="$MC02_SDK/staging_dir/toolchain-mips_34kc_gcc-4.8-linaro_uClibc-0.9.33.2/bin/mips-openwrt-linux-uclibc-gcc"
elf=$(mktemp /tmp/mc02-gpio.XXXXXX.elf)
log=$(mktemp /tmp/mc02-gpio.XXXXXX.log)
ppm=$(mktemp /tmp/mc02-oled.XXXXXX.ppm)
trap 'rm -f "$elf" "$log" "$ppm"' EXIT

[[ -x $qemu && -x $cc ]] || { echo "missing QEMU build or MIPS compiler" >&2; exit 1; }
"$cc" -nostdlib -Wl,-T,"$here/gpio_smoke.ld" -o "$elf" "$here/gpio_smoke.S"
MC02_OLED_PPM="$ppm" timeout 3 "$qemu" -M ar9342 -cpu 74Kf -m 128M -kernel "$elf" \
    -nographic -monitor none -serial stdio >"$log" 2>&1 || true

if rg -qF G "$log" && ! rg -qF F "$log" &&
   [[ $(stat -c%s "$ppm") -eq 24590 ]] &&
   file "$ppm" | rg -q 'Netpbm image data, size = 128 x 64'; then
    echo "gpio_oled=PASS"
    exit 0
fi
cat "$log" >&2
echo "gpio=FAIL" >&2
exit 1
