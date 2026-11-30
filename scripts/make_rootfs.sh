#!/bin/bash
# make_rootfs.sh — reproducibly rebuild the minimal qemu-user rootfs for MC02 wifiapp.
#
# Creates:
#   rootfs/lib            uClibc runtime libs from the OpenWrt SDK toolchain
#                         (symlinks preserved, link targets copied too)
#   rootfs/dev|etc/robomaster/config|proc|sys|tmp|root/corefile
#   rootfs/etc/TZ         UTC0
#   rootfs/etc/hostname   rm-mc02
#   rootfs/dev nodes      null zero urandom random tty console (c*, 666) via
#                         docker run --rm --privileged -v rootfs/dev:/d alpine
#   rootfs/dev/rm_gpio_ir FIFO
#   rootfs/dev/rm_oled, rm_atsha204a -> /dev/null
#   rootfs/dev/ttyATH0, ttyGS0 -> two live socat PTYs (/tmp/ptyA, /tmp/ptyB)
# Then runs: qemu-mips -L rootfs build/skeleton.elf
#
# Everything is mirrored to /tmp/mkrootfs.log (override with LOG=...).
# golden/ (update.sh etc.) is intentionally NOT copied: out of scope.
#
# Scope: writes only rootfs/** plus /tmp transient state (log, pty links, pid).
# The socat process is left running so the two tty links stay valid; a rerun
# stops the previous socat via /tmp/mkrootfs.socat.pid.

set -euo pipefail

ROOT=$(cd -- "$(dirname -- "$0")/.." && pwd)
ROOTFS=$ROOT/rootfs
LOG=${LOG:-/tmp/mkrootfs.log}
QEMU=${QEMU:-qemu-mips}
PTY_A=/tmp/ptyA
PTY_B=/tmp/ptyB
SOCAT_PIDFILE=/tmp/mkrootfs.socat.pid
SKIP_QEMU=${SKIP_QEMU:-0}

mkdir -p -- "$(dirname -- "$LOG")"
: >"$LOG"
# Mirror stdout+stderr to the log for the whole run.
exec > >(tee -a "$LOG") 2>&1

say() { printf '%s\n' "$*"; }
die() { printf 'ERROR: %s\n' "$*" >&2; exit 1; }
step() { printf '\n== %s ==\n' "$*"; }

step "make_rootfs $(date -u +%Y-%m-%dT%H:%M:%SZ)"
say "repo:   $ROOT"
say "rootfs: $ROOTFS"
say "log:    $LOG"

case $ROOTFS in
  */rootfs) ;;
  *) die "unexpected rootfs path, refusing: $ROOTFS" ;;
esac

# ---------------------------------------------------------------------------
# Locate the SDK toolchain (first match, sorted for determinism).
# ---------------------------------------------------------------------------
shopt -s nullglob
sdks=("$ROOT"/sdk/OpenWrt-SDK-*)
(( ${#sdks[@]} > 0 )) || die "no sdk/OpenWrt-SDK-* directory"
mapfile -t sdks < <(printf '%s\n' "${sdks[@]}" | sort)
SDK=${sdks[0]}

tcs=("$SDK"/staging_dir/toolchain-*)
(( ${#tcs[@]} > 0 )) || die "no staging_dir/toolchain-* under $SDK"
mapfile -t tcs < <(printf '%s\n' "${tcs[@]}" | sort)
TCLIB=${tcs[0]}/lib
[ -d "$TCLIB" ] || die "toolchain lib dir missing: $TCLIB"

say "sdk:    $SDK"
say "tclib:  $TCLIB"

# ---------------------------------------------------------------------------
# Fresh tree.
# ---------------------------------------------------------------------------
step "create rootfs tree"
if ! rm -rf -- "$ROOTFS" 2>/tmp/mkrootfs.rm.err; then
  # device nodes created by the privileged docker step are root-owned
  docker run --rm --privileged -v "$ROOTFS/dev:/d" alpine sh -c 'chmod -R a+rwX /d' >/dev/null 2>&1 || true
  rm -rf -- "$ROOTFS"
fi
mkdir -p -- "$ROOTFS"/{dev,etc/robomaster/config,proc,sys,tmp,root/corefile,lib}
chmod 1777 -- "$ROOTFS/tmp"
say "dirs: dev etc/robomaster/config proc sys tmp root/corefile lib (tmp mode 1777)"

# ---------------------------------------------------------------------------
# uClibc runtime libraries: copy each entry as-is (so .so.0 stays a symlink)
# and follow the link chain, copying each target under its own name.
# ---------------------------------------------------------------------------
step "copy uClibc runtime libraries (symlinks preserved)"

copy_lib() {
  local name=$1 src=$TCLIB/$1 cur tgt
  [ -e "$src" ] || die "missing toolchain library: $src"
  cp -a -- "$src" "$ROOTFS/lib/"
  cur=$src
  while [ -L "$cur" ]; do
    tgt=$(readlink -- "$cur")
    case $tgt in
      /*) die "absolute symlink not supported: $cur -> $tgt" ;;
      *)  tgt=$(dirname -- "$cur")/$tgt ;;
    esac
    [ -e "$tgt" ] || die "dangling symlink chain: $cur -> $tgt"
    cp -a -- "$tgt" "$ROOTFS/lib/"
    cur=$tgt
  done
  if [ -L "$src" ]; then
    say "  $name -> $(readlink -- "$src")"
  else
    say "  $name (regular file)"
  fi
}

for lib in ld-uClibc.so.0 libc.so.0 libpthread.so.0 libm.so.0 libdl.so.0 libgcc_s.so.1; do
  copy_lib "$lib"
done

# ---------------------------------------------------------------------------
# etc files.
# ---------------------------------------------------------------------------
step "write etc/TZ and etc/hostname"
printf 'UTC0\n' >"$ROOTFS/etc/TZ"
printf 'rm-mc02\n' >"$ROOTFS/etc/hostname"
say "etc/TZ       = $(<"$ROOTFS/etc/TZ")"
say "etc/hostname = $(<"$ROOTFS/etc/hostname")"

# ---------------------------------------------------------------------------
# Device nodes need CAP_MKNOD: create them in a throwaway privileged container
# with rootfs/dev bind-mounted at /d.
# ---------------------------------------------------------------------------
step "create device nodes via docker (alpine, --privileged)"
command -v docker >/dev/null 2>&1 || die "docker not found"
docker info >/dev/null 2>&1 || die "docker daemon not reachable"
docker run --rm --privileged -v "$ROOTFS/dev:/d" alpine sh -c '
  set -eu
  rm -f /d/null /d/zero /d/urandom /d/random /d/tty /d/console
  mknod /d/null    c 1 3
  mknod /d/zero    c 1 5
  mknod /d/urandom c 1 9
  mknod /d/random  c 1 8
  mknod /d/tty     c 5 0
  mknod /d/console c 5 1
  chmod 666 /d/null /d/zero /d/urandom /d/random /d/tty /d/console
'
say "created: null(1,3) zero(1,5) urandom(1,9) random(1,8) tty(5,0) console(5,1), mode 666"

# ---------------------------------------------------------------------------
# FIFO and fixed symlink stubs.
# ---------------------------------------------------------------------------
step "create device stubs"
mkfifo -m 666 "$ROOTFS/dev/rm_gpio_ir"
ln -sfn /dev/null "$ROOTFS/dev/rm_oled"
ln -sfn /dev/null "$ROOTFS/dev/rm_atsha204a"
say "rm_gpio_ir  (fifo, mode 666)"
say "rm_oled     -> /dev/null"
say "rm_atsha204a -> /dev/null"

# ---------------------------------------------------------------------------
# Two socat PTYs.  socat's link= option creates /tmp/ptyA and /tmp/ptyB as
# symlinks to the slave sides (/dev/pts/N); readlink those and point the
# rootfs devices at them.  socat is left running so the links stay useful.
# ---------------------------------------------------------------------------
step "start socat PTYs and link ttyATH0/ttyGS0"
command -v socat >/dev/null 2>&1 || die "socat not found"

if [ -f "$SOCAT_PIDFILE" ]; then
  oldpid=$(<"$SOCAT_PIDFILE")
  if [ -n "$oldpid" ] && kill -0 "$oldpid" 2>/dev/null; then
    kill "$oldpid" 2>/dev/null || true
    say "stopped previous socat pid $oldpid"
  fi
  rm -f -- "$SOCAT_PIDFILE"
fi
rm -f -- "$PTY_A" "$PTY_B"

nohup socat pty,raw,echo=0,link="$PTY_A" pty,raw,echo=0,link="$PTY_B" \
  </dev/null >/dev/null 2>&1 &
SOCAT_PID=$!
printf '%s\n' "$SOCAT_PID" >"$SOCAT_PIDFILE"
say "socat pid $SOCAT_PID (pidfile $SOCAT_PIDFILE)"

for _ in $(seq 1 200); do
  [ -L "$PTY_A" ] && [ -L "$PTY_B" ] && break
  kill -0 "$SOCAT_PID" 2>/dev/null || break
  sleep 0.05
done
[ -L "$PTY_A" ] && [ -L "$PTY_B" ] || die "socat did not create $PTY_A / $PTY_B"
[ -e "$PTY_A" ] && [ -e "$PTY_B" ] || die "socat pty links are dangling"

PTY_A_TGT=$(readlink -- "$PTY_A")
PTY_B_TGT=$(readlink -- "$PTY_B")
case $PTY_A_TGT in /dev/pts/*) ;; *) die "unexpected pty target: $PTY_A_TGT" ;; esac
case $PTY_B_TGT in /dev/pts/*) ;; *) die "unexpected pty target: $PTY_B_TGT" ;; esac

ln -sfn -- "$PTY_A_TGT" "$ROOTFS/dev/ttyATH0"
ln -sfn -- "$PTY_B_TGT" "$ROOTFS/dev/ttyGS0"
say "ttyATH0 -> $PTY_A_TGT   ($PTY_A)"
say "ttyGS0  -> $PTY_B_TGT   ($PTY_B)"

# ---------------------------------------------------------------------------
# Verification: dump the tree, then run the qemu smoke test exactly as
# specified: qemu-mips -L rootfs build/skeleton.elf
# ---------------------------------------------------------------------------
step "resulting rootfs"
find "$ROOTFS" -mindepth 1 -maxdepth 4 -printf '%y %m %p -> %l\n' | sort

step "qemu smoke test"
if [ "$SKIP_QEMU" = 1 ]; then
  say "SKIP_QEMU=1: skipped"
elif [ ! -f "$ROOT/build/skeleton.elf" ]; then
  say "WARN: build/skeleton.elf missing, skipped (run scripts/build_skeleton.sh)"
elif ! command -v "$QEMU" >/dev/null 2>&1; then
  say "WARN: $QEMU not found, skipped"
else
  say "\$ $QEMU -L rootfs build/skeleton.elf   (cwd: $ROOT)"
  set +e
  qemu_out=$(cd "$ROOT" && "$QEMU" -L rootfs build/skeleton.elf 2>&1)
  qemu_rc=$?
  set -e
  [ -z "$qemu_out" ] || printf '%s\n' "$qemu_out"
  say "qemu exit code: $qemu_rc"
  [ "$qemu_rc" -eq 0 ] || die "qemu smoke test failed (exit $qemu_rc)"
  say "qemu smoke test: PASS"
fi

step "done"
say "log: $LOG"
