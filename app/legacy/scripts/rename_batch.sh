#!/bin/bash
# Hard-gate wrapper for a rename batch: clean build, compile/reloc/ABI/rename checks, optional qemu.
set -uo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
cd "$ROOT"
QEMU=0
SKIP_OBJECTS=0
REQUIRE_MERGED=0
for a in "$@"; do
  case "$a" in
    --qemu) QEMU=1 ;;
    --skip-objects) SKIP_OBJECTS=1 ;;
    --require-merged) REQUIRE_MERGED=1 ;;
    *) echo "usage: $0 [--qemu] [--skip-objects] [--require-merged]" >&2; exit 2 ;;
  esac
done
STAMP=$(date -u +%Y%m%dT%H%M%SZ)
LOG=""$BUILD"/rename_batches/batch_${STAMP}.log"
mkdir -p "$BUILD"/rename_batches
: > "$LOG"
exec > >(tee -a "$LOG") 2>&1

fail() { echo "FAIL: $*"; exit 1; }

echo "== clean build =="
rm -rf "$BUILD"/objs
rm -f "$BUILD"/wifiapp_rel.elf.reloc_stamp
bash scripts/rebuild.sh || fail "rebuild.sh failed"

echo "== compile results =="
awk -F '\t' '$2!="OK"{print; n++} END{exit (n>0)}' "$BUILD"/compile_results.tsv || fail "compile_all has FAIL rows"
# rebuild.sh's stdout is this log; check the last extras line
if ! grep -E "extras ok=[0-9]+ bad=0" "$LOG" >/dev/null; then
  fail "compile_extras reported failures (or no summary)"
fi

echo "== relocation =="
if awk -F '\t' '$4=="-"{print; n++} END{exit (n>0)}' "$BUILD"/reloc_report.tsv; then :; else
  fail "relocation rejects"
fi
grep -E "unmapped 0" "$LOG" >/dev/null || fail "relocator did not report unmapped 0"

echo "== ABI =="
python3 -I scripts/abi_check.py --stage all "$BUILD"/wifiapp_rel.elf || fail "abi_check failed"

echo "== rename checks =="
if [ "$SKIP_OBJECTS" = 1 ]; then
  python3 -I scripts/rename_check.py --skip-objects || fail "rename_check failed"
else
  python3 -I scripts/rename_check.py || fail "rename_check failed"
fi

if [ "$REQUIRE_MERGED" = 1 ]; then
  echo "== merged-tree checks =="
  [ ! -d src/decomp2 ] || fail "src/decomp2 still present"
  [ -f "$MC02_APP/reference/decomp2_ghidra.tar.gz" ] || fail "app/reference/decomp2_ghidra.tar.gz missing"
  python3 -I scripts/file_count_gate.py --max 200 || fail "file_count_gate failed"
  sha256sum -c "$BUILD"/merge_baseline/headers.sha256 >/dev/null || fail "frozen header hash mismatch"
fi

if [ "$QEMU" = 1 ]; then
  echo "== qemu smoke ==="
  timeout 120 bash "$MC02_ROOT/env/qemu/user/qemu_smoke.sh" || fail "qemu_smoke failed"
fi

echo "BATCH OK: $LOG"
