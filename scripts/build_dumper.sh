#!/bin/bash
# Build the static MIPS rootfs dumper (no libc dependency on device).
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
SDK=$(ls -d "$ROOT"/sdk/OpenWrt-SDK-* | head -1)
TC=$(ls -d "$SDK"/staging_dir/toolchain-* | head -1)
export STAGING_DIR="$SDK/staging_dir/target-mips_34kc_uClibc-0.9.33.2"
OUT=${1:-$ROOT/build/dump_pkg/dumper.elf}
mkdir -p "$(dirname "$OUT")"
"$TC/bin/mips-openwrt-linux-uclibc-gcc" -std=gnu99 -EB -mips32r2 -mabi=32 -msoft-float \
  -Os -static -Wl,--gc-sections -o "$OUT" "$ROOT/src/dumper/dump.c" -lpthread
"$TC/bin/mips-openwrt-linux-uclibc-strip" "$OUT"
ls -l "$OUT"
