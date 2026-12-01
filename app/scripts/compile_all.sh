#!/bin/bash
# Compile every decompiled function from the cluster containers.
set -uo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
mkdir -p "$BUILD/objs" "$BUILD/unit_src"
rm -rf "$BUILD/unit_src"
mkdir -p "$BUILD/unit_src"
: > "$BUILD/compile_results.tsv"
if ! python3 -I "$ROOT/scripts/extract_units.py" --outdir "$BUILD/unit_src" --kind decomp \
      >/tmp/merge_extract_units.log 2>&1; then
  echo "compile_all: extract_units failed" >&2
  cat /tmp/merge_extract_units.log >&2
  exit 1
fi
ok=0; bad=0
while IFS=$'\t' read -r kind unit cluster order addr symbol object source cname; do
  case "$kind" in decomp) ;; *) continue ;; esac
  src="$BUILD/unit_src/$unit.c"
  if [ ! -f "$src" ]; then
    printf '%s\tFAIL\tmissing extracted source\n' "$unit" >> "$BUILD/compile_results.tsv"
    bad=$((bad+1))
    continue
  fi
  if "${TRYCC:-$ROOT/scripts/try_compile.sh}" "$src" "$BUILD/objs/$unit.o" 2>"/tmp/cc_$unit.err"; then
    printf '%s\tOK\n' "$unit" >> "$BUILD/compile_results.tsv"; ok=$((ok+1))
  else
    printf '%s\tFAIL\t%s\n' "$unit" "$(grep -m1 error "/tmp/cc_$unit.err" | cut -c1-160)" >> "$BUILD/compile_results.tsv"; bad=$((bad+1))
  fi
done < <(grep -v '^#' "$ROOT/src/merge_units.tsv")
echo "compile_all: ok=$ok fail=$bad"
