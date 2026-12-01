#!/bin/bash
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
cd "$MC02_APP"
mkdir -p "$MC02_BUILD_APP/objs"
TRYCC="$MC02_APP/scripts/try_compile_rel.sh" bash "$MC02_APP/scripts/compile_all.sh"
bash "$MC02_APP/scripts/compile_extras.sh"
bash "$MC02_APP/scripts/build_all_rel.sh"
python3 -I "$MC02_APP/scripts/relocate_blobs.py" "$MC02_BUILD_APP/wifiapp_rel.elf" --report "$MC02_BUILD_APP/reloc_report.tsv"
bash "$MC02_APP/scripts/build_qemu.sh"
