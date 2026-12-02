#!/bin/bash
# Add LAB aliases to decomp objects and compile the 8 standalone extras.
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
mkdir -p "$BUILD/objs" "$BUILD/unit_src"
python3 -I "$ROOT/scripts/extract_units.py" --outdir "$BUILD/unit_src" --kind extra --no-clean

ok=0; bad=0; aliases=0
fail() { echo "compile_extras: $*" >&2; bad=$((bad+1)); }

# 95 alias-only entries: LAB_<addr> at .text:0 of the matching decomp object.
while IFS=$'\t' read -r lab_addr target_stem target_symbol; do
  case "$lab_addr" in ''|\#*) continue ;; esac
  o="$BUILD/objs/$target_stem.o"
  if [ ! -f "$o" ]; then fail "missing object $o for LAB_$lab_addr"; continue; fi
  vals=$(readelf -sW "$o" | awk '$4=="FUNC" && $7!="UND" {print $2}')
  n=$(printf '%s\n' "$vals" | sed '/^$/d' | wc -l)
  if [ "$n" -ne 1 ]; then
    fail "$target_stem: expected one FUNC, got [$vals]"; continue
  fi
  if [ $((16#${vals:-0})) -ne 0 ]; then
    fail "$target_stem: FUNC not at .text:0 (value $vals)"; continue
  fi
  if llvm-nm-18 --defined-only "$o" 2>/dev/null | awk -v s="LAB_$lab_addr" '$3==s{found=1} END{exit !found}'; then
    aliases=$((aliases+1)); continue
  fi
  if llvm-objcopy-18 --add-symbol "LAB_$lab_addr=.text:0" "$o"; then
    aliases=$((aliases+1))
  else
    fail "objcopy add-symbol LAB_$lab_addr -> $target_stem failed"
  fi
done < <(grep -v '^#' "$ROOT/src/lab_alias_map.tsv")

# 8 standalone extras: compile, rename the C function to FUN_<addr>, add LAB_<addr>.
while IFS=$'\t' read -r kind unit cluster order addr symbol object source cname; do
  [ "$kind" = "extra" ] || continue
  src="$BUILD/unit_src/$unit.c"
  out="$BUILD/objs/extra_$unit.o"
  if [ ! -f "$src" ]; then fail "missing extracted source $src"; continue; fi
  dn=$(sed -nE 's/^[A-Za-z_][A-Za-z0-9_ ]*[ *]([A-Za-z_][A-Za-z0-9_]*)\(.*/\1/p' "$src" | head -1)
  if ! TRYOWN="$dn" "$ROOT/scripts/try_compile_rel.sh" "$src" "$out" 2>"/tmp/ex_$unit.err"; then
    fail "compile $unit failed"; continue
  fi
  if [ -n "$dn" ] && [ "$dn" != "FUN_$addr" ]; then
    if ! llvm-objcopy-18 --redefine-sym "$dn=FUN_$addr" "$out"; then
      fail "redefine-sym $dn=FUN_$addr failed for $unit"; continue
    fi
  fi
  val=$(llvm-nm-18 --defined-only "$out" 2>/dev/null | awk '$2=="T"{print $1; exit}')
  if [ -z "$val" ]; then fail "$unit: no defined text symbol"; continue; fi
  if ! llvm-objcopy-18 --add-symbol "LAB_$addr=.text:0x$val" "$out"; then
    fail "add-symbol LAB_$addr -> $unit failed"; continue
  fi
  ok=$((ok+1))
done < <(grep -v '^#' "$ROOT/src/merge_units.tsv" | awk -F '\t' '$1=="extra"' | sort -t $'\t' -k2,2)

echo "extras ok=$ok bad=$bad aliases=$aliases"
if [ "$bad" -ne 0 ] || [ "$ok" -ne 8 ] || [ "$aliases" -ne 95 ]; then
  exit 1
fi
