#!/bin/bash
# Compile every decompiled function; record per-file result.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
mkdir -p "$ROOT/build/objs"
: > "$ROOT/build/compile_results.tsv"
ok=0; bad=0
for f in "$ROOT"/src/decomp/[0-9]*.c; do
  case $(basename "$f") in 00411734__init.c|00412000___start.c|00446140__fini.c) continue;; esac
  b=$(basename "$f" .c)
  if "${TRYCC:-$ROOT/scripts/try_compile.sh}" "$f" "$ROOT/build/objs/$b.o" 2>"/tmp/cc_$b.err"; then
    printf '%s\tOK\n' "$b" >> "$ROOT/build/compile_results.tsv"; ok=$((ok+1))
  else
    printf '%s\tFAIL\t%s\n' "$b" "$(grep -m1 error "/tmp/cc_$b.err" | cut -c1-160)" >> "$ROOT/build/compile_results.tsv"; bad=$((bad+1))
  fi
done
echo "compile_all: ok=$ok fail=$bad"
