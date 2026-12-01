#!/usr/bin/env bash
# migration/rollback.sh - undo the migration operations recorded in
# manifests/migration.ops.tsv, newest first.
#
#   migration/rollback.sh [OPS_FILE]
#
# Restores moves, removes created symlinks and empty directories, restores
# recorded modes, and copies back pre-rewrite backups.  It stops at the first
# conflict (pre-existing old path, missing new path, non-empty directory, ...)
# and reports exactly how many operations remain.  Test it on a copy before
# relying on it.
set -euo pipefail

ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)
OPS=${1:-$ROOT/manifests/migration.ops.tsv}

die() { printf 'rollback.sh: %s\n' "$*" >&2; exit 1; }

[ -f "$OPS" ] || die "ops file not found: $OPS"

lines=()
while IFS= read -r line; do
    [ -n "$line" ] || continue
    case $line in op$'\t'src$'\t'dst$'\t'utc) continue ;; esac
    lines+=("$line")
done <"$OPS"

total=${#lines[@]}
index=$total
fail=0
for ((i = total - 1; i >= 0; i--)); do
    IFS=$'\t' read -r op src dst ts <<<"${lines[i]}"
    case $op in
        mv)
            abs_src=$ROOT/$src
            abs_dst=$ROOT/$dst
            if [ ! -e "$abs_dst" ] && [ ! -L "$abs_dst" ]; then
                echo "FAIL[$i]: cannot restore $src, current path missing: $dst" >&2
                fail=1
            elif [ -e "$abs_src" ] || [ -L "$abs_src" ]; then
                echo "FAIL[$i]: cannot restore $src, old path already exists" >&2
                fail=1
            else
                mkdir -p -- "$(dirname -- "$abs_src")"
                mv -- "$abs_dst" "$abs_src"
                echo "restored $src"
            fi
            ;;
        mkdir)
            abs_src=$ROOT/$src
            if [ -d "$abs_src" ]; then
                if rmdir -- "$abs_src" 2>/dev/null; then
                    echo "removed dir $src"
                else
                    echo "FAIL[$i]: directory not empty: $src" >&2
                    fail=1
                fi
            else
                echo "skip mkdir $src (already absent)"
            fi
            ;;
        symlink)
            abs_src=$ROOT/$src
            if [ -L "$abs_src" ]; then
                rm -- "$abs_src"
                echo "removed symlink $src"
            elif [ -e "$abs_src" ]; then
                echo "FAIL[$i]: expected symlink, found real path: $src" >&2
                fail=1
            fi
            ;;
        chmod)
            abs_src=$ROOT/$src
            old=${dst%%:*}
            if [ -e "$abs_src" ] || [ -L "$abs_src" ]; then
                chmod -- "$old" "$abs_src"
                echo "restored mode $old on $src"
            else
                echo "FAIL[$i]: chmod target missing: $src" >&2
                fail=1
            fi
            ;;
        rewrite)
            abs_src=$ROOT/$src
            abs_dst=$ROOT/$dst
            if [ ! -f "$abs_dst" ]; then
                echo "FAIL[$i]: backup missing: $dst" >&2
                fail=1
            else
                mkdir -p -- "$(dirname -- "$abs_src")"
                cp -p -- "$abs_dst" "$abs_src"
                echo "restored rewritten file $src"
            fi
            ;;
        note)
            echo "note: $src $dst (manual review; nothing to undo)"
            ;;
        *)
            echo "FAIL[$i]: unknown op '$op'" >&2
            fail=1
            ;;
    esac
    if [ "$fail" = 1 ]; then
        remaining=$i
        echo "rollback stopped; $remaining recorded operation(s) before the failure were not attempted." >&2
        echo "inspect $OPS and the paths above before retrying." >&2
        exit 1
    fi
done

echo "rollback: all $total recorded operations undone"
