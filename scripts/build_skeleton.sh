#!/bin/bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SDK=$(ls -d "$ROOT"/sdk/OpenWrt-SDK-* | head -1)
TC=$(ls -d "$SDK"/staging_dir/toolchain-* | head -1)
export STAGING_DIR="$SDK/staging_dir/target-mips_34kc_uClibc-0.9.33.2"
CC="$TC/bin/mips-openwrt-linux-uclibc-gcc"
cd "$ROOT"
"$CC" -EB -mips32r2 -mabi=32 -msoft-float -mabicalls -Os \
  -ffunction-sections -fdata-sections -std=gnu99 -nostartfiles \
  "$TC/mips-openwrt-linux-uclibc/lib/crti.o" src/start.S src/main.c src/golden_data.S src/sigbus.c "$TC/mips-openwrt-linux-uclibc/lib/crtn.o" \
  -Wl,-T,src/link.ld -Wl,-e,__start -Wl,--export-dynamic -Wl,-Map=build/map.txt \
  -Wl,--dynamic-linker=/lib/ld-uClibc.so.0 \
  -o build/skeleton.elf
