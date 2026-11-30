#!/bin/bash
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
ok=0; bad=0
for f in "$ROOT"/src/decomp_extra/*.c; do
  b=$(basename "$f" .c); a=${b#LAB_}
  dn=$(sed -nE 's/^[A-Za-z_][A-Za-z0-9_ ]*[ *]([A-Za-z_][A-Za-z0-9_]*)\(.*/\1/p' "$f" | head -1)
  full=$(ls "$ROOT"/src/decomp/${a}_*.c 2>/dev/null | head -1)
  if [ -n "$full" ]; then
    rm -f "$ROOT/build/objs/extra_$b.o"
    o="$ROOT/build/objs/$(basename "$full" .c).o"
    [ -f "$o" ] && llvm-objcopy-18 --add-symbol "LAB_$a=.text:0" "$o" 2>/dev/null || true
    continue
  fi
  if TRYOWN="$dn" "$ROOT/scripts/try_compile_rel.sh" "$f" "$ROOT/build/objs/extra_$b.o" 2>/tmp/ex_$b.err; then
    o="$ROOT/build/objs/extra_$b.o"
    [ -n "$dn" ] && [ "$dn" != "FUN_$a" ] && llvm-objcopy-18 --redefine-sym "$dn=FUN_$a" "$o" 2>/dev/null || true
    val=$(llvm-nm-18 --defined-only "$o" 2>/dev/null | awk '$2=="T"{print $1; exit}')
    [ -n "$val" ] && llvm-objcopy-18 --add-symbol "LAB_$a=.text:0x$val" "$o" 2>/dev/null || true
    ok=$((ok+1))
  else bad=$((bad+1)); echo "FAIL $b"; fi
done
echo "extras ok=$ok bad=$bad"
