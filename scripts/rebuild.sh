#!/bin/bash
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
mkdir -p build/objs
TRYCC="$ROOT/scripts/try_compile_rel.sh" bash scripts/compile_all.sh
bash scripts/compile_extras.sh
bash scripts/build_all_rel.sh
python3 -I scripts/relocate_blobs.py build/wifiapp_rel.elf --report build/reloc_report.tsv
