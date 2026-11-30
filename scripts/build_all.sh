#!/bin/bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SDK=$(ls -d "$ROOT"/sdk/OpenWrt-SDK-* | head -1)
TC=$(ls -d "$SDK"/staging_dir/toolchain-* | head -1)
export STAGING_DIR="$SDK/staging_dir/target-mips_34kc_uClibc-0.9.33.2"
CC="$TC/bin/mips-openwrt-linux-uclibc-gcc"
cd "$ROOT"
"$CC" -EB -mips32r2 -mabi=32 -msoft-float -mabicalls -Os -nostartfiles \
  "$TC/mips-openwrt-linux-uclibc/lib/crti.o" src/start.S src/golden_data.S src/ghosts.c \
  build/objs/*.o "$TC/mips-openwrt-linux-uclibc/lib/crtn.o" -lpthread -lm -ldl \
  -Wl,-T,src/link.ld -Wl,-e,__start -Wl,--export-dynamic \
  -Wl,--dynamic-linker=/lib/ld-uClibc.so.0 -Wl,-Map=build/map_all.txt \
  -o build/wifiapp.elf
