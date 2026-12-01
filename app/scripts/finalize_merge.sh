#!/bin/bash
# Guarded finalization: archive the raw decomp2 tree and move originals out of
# the live source tree after the A/B gate is green.  Nothing is deleted: moved
# trees stay under "$BUILD"/merge_backup/.
set -euo pipefail
MC02_ROOT=$(cd "$(dirname "$0")/../.." && pwd)
. "$MC02_ROOT/env/env.sh"
ROOT="$MC02_APP"
BUILD="$MC02_BUILD_APP"
cd "$ROOT"

if [ "${MERGE_AB_PASSED:-0}" != "1" ]; then
  echo "refusing: set MERGE_AB_PASSED=1 only after 'bash scripts/rename_batch.sh --qemu' is green" >&2
  exit 2
fi
if [ ! -f "$BUILD"/merge_backup/LATEST ]; then
  echo "refusing: "$BUILD"/merge_backup/LATEST missing" >&2
  exit 2
fi
BACKUP=$(cat "$BUILD"/merge_backup/LATEST)
[ -d "$BACKUP" ] || { echo "refusing: backup dir $BACKUP missing" >&2; exit 2; }

archive_decomp2() {
  [ -d src/decomp2 ] || { echo "src/decomp2 already absent"; return 0; }
  local tar=$MC02_APP/reference/decomp2_ghidra.tar.gz
  tar --sort=name --mtime=@0 --owner=0 --group=0 -C "$MC02_APP/src" -czf "$tar" decomp2
  local n_c index
  n_c=$(tar -tzf "$tar" | grep -c '\.c$' || true)
  index=$(tar -tzf "$tar" | grep -c 'index\.tsv$' || true)
  [ "$n_c" -eq 1019 ] || { echo "archive: expected 1019 .c, got $n_c" >&2; exit 1; }
  [ "$index" -eq 1 ] || { echo "archive: index.tsv missing" >&2; exit 1; }
  local check="$BUILD"/archive_check_$(date -u +%Y%m%dT%H%M%SZ)"
  mkdir -p "$check"
  tar -C "$check" -xzf "$tar"
  diff -r src/decomp2 "$check/decomp2" >/dev/null || { echo "archive: extracted tree differs" >&2; exit 1; }
  sha256sum "$tar" > "$BACKUP/decomp2_tar.sha256"
  mkdir -p "$BACKUP/decomp2_removed"
  [ ! -e "$BACKUP/decomp2_removed/decomp2" ] || { echo "archive: backup target exists" >&2; exit 1; }
  mv src/decomp2 "$BACKUP/decomp2_removed/decomp2"
  echo "archived src/decomp2 -> $tar; raw tree moved to $BACKUP/decomp2_removed/decomp2"
}

delete_originals() {
  [ -f src/merge_units.tsv ] || { echo "missing src/merge_units.tsv" >&2; exit 1; }
  local moved=0
  while IFS= read -r source; do
    [ -n "$source" ] || continue
    case "$source" in
      src/decomp/*|src/decomp_extra/*) ;;
      *) echo "refusing unexpected source path: $source" >&2; exit 1 ;;
    esac
    case "$(basename "$source")" in cluster_*) echo "refusing cluster source: $source" >&2; exit 1 ;; esac
    [ -f "$source" ] || { echo "missing original: $source" >&2; exit 1; }
    local dst="$BACKUP/originals_removed/$source"
    mkdir -p "$(dirname "$dst")"
    [ ! -e "$dst" ] || { echo "backup target exists: $dst" >&2; exit 1; }
    mv "$source" "$dst"
    moved=$((moved+1))
  done < <(awk -F '\t' '!/^#/ && NF>=8 && $8!="" {print $8}' src/merge_units.tsv)
  [ "$moved" -eq 1128 ] || { echo "expected 1128 originals, moved $moved" >&2; exit 1; }
  if ls src/decomp | grep -qE '^[0-9a-f]{8}_.+\.c$'; then
    echo "original decomp files remain" >&2; exit 1
  fi
  if find src/decomp_extra -maxdepth 1 -type f -name '*.c' ! -name 'cluster_extra_units.c' | grep -q .; then
    echo "original extras remain" >&2; exit 1
  fi
  echo "moved $moved originals to $BACKUP/originals_removed"
}

did=0
for a in "$@"; do
  case "$a" in
    --archive-decomp2) archive_decomp2; did=1 ;;
    --delete-originals) delete_originals; did=1 ;;
    *) echo "usage: $0 [--archive-decomp2] [--delete-originals]" >&2; exit 2 ;;
  esac
done
[ "$did" -eq 1 ] || { echo "usage: $0 [--archive-decomp2] [--delete-originals]" >&2; exit 2; }
