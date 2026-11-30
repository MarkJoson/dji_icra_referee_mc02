#!/bin/bash
# Hard-gate wrapper for a rename batch: clean build, compile/reloc/ABI/rename checks, optional qemu.
set -uo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
cd "$ROOT"
QEMU=0
SKIP_OBJECTS=0
for a in "$@"; do
  case "$a" in
    --qemu) QEMU=1 ;;
    --skip-objects) SKIP_OBJECTS=1 ;;
    *) echo "usage: $0 [--qemu] [--skip-objects]" >&2; exit 2 ;;
  esac
done
STAMP=$(date -u +%Y%m%dT%H%M%SZ)
LOG="build/rename_batches/batch_${STAMP}.log"
mkdir -p build/rename_batches
: > "$LOG"
exec > >(tee -a "$LOG") 2>&1

fail() { echo "FAIL: $*"; exit 1; }

echo "== clean build =="
rm -rf build/objs
rm -f build/wifiapp_rel.elf.reloc_stamp
bash scripts/rebuild.sh || fail "rebuild.sh failed"

echo "== compile results =="
awk -F '\t' '$2!="OK"{print; n++} END{exit (n>0)}' build/compile_results.tsv || fail "compile_all has FAIL rows"
# rebuild.sh's stdout is this log; check the last extras line
if ! grep -E "extras ok=[0-9]+ bad=0" "$LOG" >/dev/null; then
  fail "compile_extras reported failures (or no summary)"
fi

echo "== relocation =="
if awk -F '\t' '$4=="-"{print; n++} END{exit (n>0)}' build/reloc_report.tsv; then :; else
  fail "relocation rejects"
fi
grep -E "unmapped 0" "$LOG" >/dev/null || fail "relocator did not report unmapped 0"

echo "== ABI =="
python3 -I scripts/abi_check.py --stage all build/wifiapp_rel.elf || fail "abi_check failed"

echo "== rename checks =="
if [ "$SKIP_OBJECTS" = 1 ]; then
  python3 -I scripts/rename_check.py --skip-objects || fail "rename_check failed"
else
  python3 -I scripts/rename_check.py || fail "rename_check failed"
fi

if [ "$QEMU" = 1 ]; then
  echo "== qemu smoke =="
  timeout 120 bash scripts/qemu_smoke.sh || fail "qemu_smoke failed"
fi

echo "BATCH OK: $LOG"
