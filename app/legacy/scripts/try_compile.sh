#!/bin/bash
# usage: try_compile.sh SRC.c OUT.o ; preprocess Ghidra field access, include harness headers
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
SDK="$MC02_SDK"
TC=$(ls -d "$SDK"/staging_dir/toolchain-* | head -1)
export STAGING_DIR="$SDK/staging_dir/target-mips_34kc_uClibc-0.9.33.2"
src=$1; out=$2
own=$(basename "$src" | sed -E 's/^[0-9a-f]+_//; s/\.c$//')
tmpdir=$(mktemp -d)
tmp=$tmpdir/$own.c
python3 - "$src" "$tmp" <<'PY'
import re,sys
s=open(sys.argv[1]).read()
T={1:'unsigned char',2:'unsigned short',3:'unsigned int',4:'unsigned int',5:'unsigned long long',6:'unsigned long long',7:'unsigned long long',8:'unsigned long long'}
def repl(m):
    obj,off,w=m.group(1),int(m.group(2)),int(m.group(3))
    return f'(*(%s *)((unsigned char *)&(%s) + %d))'%(T[w],obj,off)
s=re.sub(r'\bstatfs\s+(\w+)\s*;', r'struct statfs \1;', s)
s=re.sub(r'\bstat\s+(\w+)\s*;', r'struct stat \1;', s)
s=s.replace('.fds_bits','.__fds_bits')
s=re.sub(r'^(\s*)(LAB_[0-9a-fA-F]{6,8}):\s*$', r'\1\2: __asm__(".globl \2\\n\2:");', s, flags=re.M)

s=re.sub(r'(LAB_[0-9a-fA-F]{6,8}:)\s*\n(\s*\})', r'\1 ;\n\2', s)
s=re.sub(r'([A-Za-z_][A-Za-z0-9_]*(?:\[[^\]]+\])?(?:\.[A-Za-z0-9_]+)*)\._(\d+)_([1-8])_', repl, s)
open(sys.argv[2],'w').write(s)
PY
( cd "$tmpdir" && "$TC/bin/mips-openwrt-linux-uclibc-gcc" -std=gnu89 -w -msoft-float -mips32r2 -EB \
  -include "$ROOT/include/ghidra_types.h" \
  -include "$ROOT/include/ghidra_globals.h" \
  -include "$ROOT/include/ghidra_named_objects.h" \
  -include "$ROOT/include/ghidra_protos.h" \
  -include "$ROOT/include/named_values.h" -include "$ROOT/include/local_ghosts.h" \
  -DOWN_"$own" \
  $(case "$own" in LAB_*) echo -DOWN_FUN_${own#LAB_};; esac) \
  -c "$own.c" -o "$out" )
rm -rf "$tmpdir"
