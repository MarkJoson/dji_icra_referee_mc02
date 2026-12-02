#!/bin/bash
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
SDK="$MC02_SDK"
TC=$(ls -d "$SDK"/staging_dir/toolchain-* | head -1)
export STAGING_DIR="$SDK/staging_dir/target-mips_34kc_uClibc-0.9.33.2"
CC="$TC/bin/mips-openwrt-linux-uclibc-gcc"
cd "$ROOT"
"$CC" -EB -mips32r2 -mabi=32 -msoft-float -mabicalls -Os -fno-jump-tables -std=gnu99 -nostartfiles \
  "$TC/mips-openwrt-linux-uclibc/lib/crti.o" src/golden_data_combined.S src/start.S src/ghosts.c \
  "$BUILD"/objs/*.o "$TC/mips-openwrt-linux-uclibc/lib/crtn.o" -lpthread -lm -ldl \
  -Wl,-T,src/link_rel.ld -Wl,-e,__start -Wl,-z,now -Wl,--export-dynamic \
  -Wl,--dynamic-linker=/lib/ld-uClibc.so.0 -Wl,-Map="$BUILD"/map_rel.txt \
  -o "$BUILD"/wifiapp_rel.elf
