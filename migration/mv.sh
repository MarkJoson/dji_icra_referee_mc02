#!/usr/bin/env bash
# migration/mv.sh - logged, non-overwriting filesystem operations for the
# rebuild_mc02 layering migration.
#
#   migration/mv.sh SRC DST            move SRC to DST (DST must not exist)
#   migration/mv.sh --mkdir DIR        create DIR and log it
#   migration/mv.sh --symlink TARGET LINK
#   migration/mv.sh --chmod MODE PATH  record old mode, then chmod
#   migration/mv.sh --rewrite FILE BACKUP
#                                      copy FILE to BACKUP before hand edits
#
# Relative paths are resolved against the workspace root (the parent of this
# script's directory), never the caller's cwd.  Every operation is validated
# before it runs, conflicts fail immediately (no `mv -n`), and the operation is
# appended to manifests/migration.ops.tsv only after it succeeds.  Paths
# containing tab or newline are rejected so the TSV stays reliable.
set -euo pipefail

ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd -P)
LOG=$ROOT/manifests/migration.ops.tsv

die() { printf 'mv.sh: %s\n' "$*" >&2; exit 1; }

usage() {
    sed -n '2,18p' "$0" >&2
    exit 2
}

check_path() {
    case $1 in
        *$'\t'*|*$'\n'*|'') die "path is empty or contains tab/newline: $1" ;;
    esac
}

# Absolute, lexically normalised path.  The final component is never resolved,
# so symlinks are moved/removed as links rather than as their targets.
abs_path() {
    local p=$1 d b suffix=
    case $p in
        /*) ;;
        *) p=$ROOT/$p ;;
    esac
    d=$(dirname -- "$p")
    b=$(basename -- "$p")
    while [ ! -d "$d" ]; do
        suffix="/$(basename -- "$d")$suffix"
        d=$(dirname -- "$d")
    done
    printf '%s%s/%s' "$(cd -- "$d" && pwd -P)" "$suffix" "$b"
}

check_under_root() {
    case $1 in
        "$ROOT"|"$ROOT"/*) ;;
        *) die "path escapes workspace: $1" ;;
    esac
}

rel() {
    local p=$1
    case $p in
        "$ROOT"/*) printf '%s' "${p#"$ROOT"/}" ;;
        *) printf '%s' "$p" ;;
    esac
}

log_op() {
    local op=$1 src=$2 dst=$3
    check_path "$src"
    if [ -n "$dst" ]; then check_path "$dst"; fi
    printf '%s\t%s\t%s\t%s\n' "$op" "$(rel "$src")" "$(rel "$dst")" \
        "$(date -u +%Y-%m-%dT%H:%M:%SZ)" >>"$LOG"
}

ensure_parent() {
    local parent missing=() p
    parent=$(dirname -- "$1")
    p=$parent
    while [ ! -d "$p" ]; do
        missing+=("$p")
        p=$(dirname -- "$p")
    done
    check_under_root "$(cd -- "$p" && pwd -P)"
    mkdir -p -- "$parent"
    local i
    for ((i = ${#missing[@]} - 1; i >= 0; i--)); do
        log_op mkdir "${missing[i]}" ""
    done
}

op_mv() {
    [ $# -eq 2 ] || usage
    local src dst
    src=$(abs_path "$1")
    dst=$(abs_path "$2")
    check_path "$src"; check_path "$dst"
    check_under_root "$src"; check_under_root "$dst"
    [ "$src" != "$ROOT" ] || die "refusing to move the workspace root"
    [ "$dst" != "$ROOT" ] || die "refusing to move onto the workspace root"
    [ -e "$src" ] || [ -L "$src" ] || die "source does not exist: $(rel "$src")"
    [ ! -e "$dst" ] && [ ! -L "$dst" ] || die "target already exists: $(rel "$dst")"
    ensure_parent "$dst"
    mv -- "$src" "$dst"
    log_op mv "$src" "$dst"
    printf 'mv %s -> %s\n' "$(rel "$src")" "$(rel "$dst")"
}

op_mkdir() {
    [ $# -eq 1 ] || usage
    local dst
    dst=$(abs_path "$1")
    check_under_root "$dst"
    [ "$dst" != "$ROOT" ] || die "refusing to create the workspace root"
    [ ! -e "$dst" ] || die "already exists: $(rel "$dst")"
    ensure_parent "$dst"
    mkdir -- "$dst"
    log_op mkdir "$dst" ""
    printf 'mkdir %s\n' "$(rel "$dst")"
}

op_symlink() {
    [ $# -eq 2 ] || usage
    local link target dst
    target=$1
    link=$(abs_path "$2")
    check_path "$target"; check_path "$link"
    check_under_root "$link"
    [ "$link" != "$ROOT" ] || die "refusing to replace the workspace root"
    [ ! -e "$link" ] && [ ! -L "$link" ] || die "link path already exists: $(rel "$link")"
    ensure_parent "$link"
    ln -s -- "$target" "$link"
    log_op symlink "$link" "$target"
    printf 'symlink %s -> %s\n' "$(rel "$link")" "$target"
}

op_chmod() {
    [ $# -eq 2 ] || usage
    local mode=$1 path old
    path=$(abs_path "$2")
    check_path "$path"
    check_under_root "$path"
    [ -e "$path" ] || [ -L "$path" ] || die "path does not exist: $(rel "$path")"
    old=$(stat -c %a -- "$path")
    chmod -- "$mode" "$path"
    log_op chmod "$path" "$old:$mode"
    printf 'chmod %s %s -> %s\n' "$(rel "$path")" "$old" "$mode"
}

op_rewrite() {
    [ $# -eq 2 ] || usage
    local file backup
    file=$(abs_path "$1")
    backup=$(abs_path "$2")
    check_path "$file"; check_path "$backup"
    check_under_root "$file"; check_under_root "$backup"
    [ -f "$file" ] || die "file does not exist: $(rel "$file")"
    [ ! -e "$backup" ] && [ ! -L "$backup" ] || die "backup already exists: $(rel "$backup")"
    ensure_parent "$backup"
    cp -p -- "$file" "$backup"
    log_op rewrite "$file" "$backup"
    printf 'rewrite %s (backup %s)\n' "$(rel "$file")" "$(rel "$backup")"
}

[ $# -ge 1 ] || usage
case $1 in
    --mkdir) shift; op_mkdir "$@" ;;
    --symlink) shift; op_symlink "$@" ;;
    --chmod) shift; op_chmod "$@" ;;
    --rewrite) shift; op_rewrite "$@" ;;
    -h|--help) usage ;;
    *) op_mv "$@" ;;
esac
