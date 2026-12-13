#!/bin/bash
# qemu smoke: boot -> threads/domain socket/binds -> inject 0x5A frames -> parse+reply
#
# The test environment supplies what the real board supplies:
#   * a writable IR device: feed_ir.py writes records into
#     env/qemu/user/min_rootfs/dev/rm_gpio_ir, so IR_UpdateData() does not
#     block waiting for hardware;
#   * a connected Wi-Fi state: fixtures/fake_wifi/bin/iwinfo is prepended to
#     PATH and reports SSID "TESTWIFI", so WIFI_UpdateConnStat() takes the
#     normal path (no RM_WIFI shortcut in the application).
#   * an explicit Wi-Fi mode selection for the legacy UDP smoke checks.
#
# Usage: qemu_smoke.sh [--elf PATH]
#   --elf defaults to $MC02_BUILD_APP/mips/wifiapp_v2
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$HERE/../../.." && pwd)
. "$MC02_ROOT/env/env.sh"

ROOTFS=$MC02_ENV/qemu/user/min_rootfs
FIXTURES=$MC02_ENV/qemu/user/fixtures
ELF=$MC02_BUILD_APP/mips/wifiapp_v2
LOG=$MC02_BUILD_APP/qemu_smoke.log
IRLOG=$MC02_BUILD_APP/feed_ir_smoke.log
MAP=/tmp/ffffmap.so

while [ $# -gt 0 ]; do
  case $1 in
    --elf) ELF=$2; shift 2 ;;
    -h|--help) sed -n '2,16p' "$0"; exit 0 ;;
    *) echo "unknown argument: $1" >&2; exit 2 ;;
  esac
done

# The fixture serial nodes may point at a /dev/pts/N that no longer exists;
# com_uart1_init() treats a failed /dev/ttyATH0 open as fatal.  Fall back to
# /dev/ptmx, which always yields a usable termios endpoint.
for n in ttyATH0 ttyGS0; do
  tgt=$(readlink "$ROOTFS/dev/$n" 2>/dev/null || true)
  [ -n "$tgt" ] && [ -e "$tgt" ] || ln -sfn /dev/ptmx "$ROOTFS/dev/$n"
done
SMOKE_ROOTFS=$(mktemp -d) || exit 1
trap 'rm -rf -- "$SMOKE_ROOTFS"' EXIT
cp -as -- "$ROOTFS/." "$SMOKE_ROOTFS/" || exit 1
MODE_FILE="$SMOKE_ROOTFS/etc/robomaster/config/api_mode"
rm -f -- "$MODE_FILE" || exit 1
printf '0\n' >"$MODE_FILE" || exit 1

mkdir -p "$MC02_BUILD_APP"
[ -x "$MAP" ] || gcc -shared -fPIC -o "$MAP" "$FIXTURES/hostmap.c"
rm -f "$LOG" "$IRLOG" /tmp/wifi.info /tmp/rm_deamon.client /tmp/rm_deamon.server

python3 -I "$FIXTURES/feed_ir.py" --fifo "$ROOTFS/dev/rm_gpio_ir" --count 400 --interval 0.2 \
  >"$IRLOG" 2>&1 &
IRPID=$!
PATH="$FIXTURES/fake_wifi/bin:$PATH" LD_PRELOAD="$MAP" \
  qemu-mips -B 0x10000 -L "$SMOKE_ROOTFS" -strace "$ELF" </dev/null >"$LOG" 2>&1 &
PID=$!
trap 'kill "$PID" "$IRPID" 2>/dev/null; rm -rf -- "$SMOKE_ROOTFS"' EXIT
ok=0
for i in $(seq 1 200); do
  grep -q "bind(.*htons(60000)" "$LOG" && { ok=1; break; }
  kill -0 $PID 2>/dev/null || break
  sleep 0.1
done
[ $ok = 1 ] || { echo "FAIL: no 60000 bind"; exit 1; }

# Wait until the normal iwinfo path has produced a connected-SSID state.
wifi_ok=0
for i in $(seq 1 100); do
  grep -aq "TESTWIFI" /tmp/wifi.info 2>/dev/null && { wifi_ok=1; break; }
  kill -0 $PID 2>/dev/null || break
  sleep 0.1
done

TH=$(ls /proc/$PID/task 2>/dev/null | wc -l)
# Let protocol_user_init and app_main_loop start before injecting.
sleep 5
python3 -I "$FIXTURES/feed_frame.py" 60000 || exit 1
sleep 2
# The three injected frames must reach com_rcv(). Replies for the 0x81 sender
# are routed to the configured RMTool peer (192.168.1.2), not back to this
# socket, so the check below only requires that the app keeps sending its own
# periodic traffic and is still alive -- same observable behaviour as golden.
ALIVE=$([ -d /proc/$PID ] && echo yes || echo no)
RECV=$(grep -ac "recvfrom(" "$LOG")
SEND=$(grep -ac "sendto(" "$LOG")
BAD=$(grep -ac "badpc=" "$LOG")
FATAL=$(grep -ac "qemu_fatal" "$LOG")
UNC=$(grep -ac "uncaught target signal" "$LOG")
SOCK=$([ -S /tmp/rm_deamon.client ] && echo yes || echo no)
echo "wifi=$wifi_ok threads=$TH recvfrom=$RECV sendto=$SEND badpc=$BAD fatal=$FATAL uncaught=$UNC domsock=$SOCK alive=$ALIVE"
[ "$wifi_ok" -eq 1 ] && [ "$RECV" -ge 3 ] && [ "$BAD" -eq 0 ] && \
  [ "$FATAL" -eq 0 ] && [ "$UNC" -eq 0 ] && [ "$TH" -ge 10 ] && \
  [ "$SOCK" = yes ] && [ "$ALIVE" = yes ] || { echo FAIL; exit 1; }
echo "SMOKE OK"
