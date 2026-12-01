#!/usr/bin/env bash
# Assert the UART RX -> BusyBox shell -> UART TX path of the system model.
set -euo pipefail

here=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$here/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
qemu="$here/../src/qemu-8.2.2/build/qemu-system-mips"
kernel="$here/../assets/kernels/kernel_spi3.elf"
flash="$here/../assets/spi_flash_16MiB.bin"
log=$(mktemp /tmp/mc02-shell.XXXXXX.log)
fifo=$(mktemp -u /tmp/mc02-shell.XXXXXX.in)
qemu_pid=

cleanup() {
    [[ -n $qemu_pid ]] && kill "$qemu_pid" 2>/dev/null || true
    rm -f "$fifo" "$log"
}
trap cleanup EXIT

[[ -x $qemu && -f $kernel && -f $flash ]] || {
    echo "missing QEMU build or system images" >&2
    exit 1
}

# Host time is not guest time under TCG.  Keep the serial input open, wait for
# the real kernel to finish mounting JFFS2, then inject the shell command.
mkfifo "$fifo"
timeout 25 env MC02_FLASH="$flash" "$qemu" -accel tcg \
    -M ar9342 -cpu 74Kf -m 128M -L "$here/../rom" \
    -kernel "$kernel" \
    -append 'board=DJI-RM-WIFI-v2 console=ttyS0,115200 init=/bin/sh' \
    -nographic -monitor none -serial stdio <"$fifo" >"$log" 2>&1 &
qemu_pid=$!
exec 3>"$fifo"

for _ in $(seq 1 200); do
    rg -qF 'Freeing unused kernel memory' "$log" && break
    sleep 0.1
done

if rg -qF 'Freeing unused kernel memory' "$log"; then
    printf 'echo QEMU_SHELL_READY\nexit\n' >&3
fi
exec 3>&-

for _ in $(seq 1 100); do
    rg -qF QEMU_SHELL_READY "$log" && break
    sleep 0.1
done
if rg -q '^QEMU_SHELL_READY\r?$' "$log"; then
    kill "$qemu_pid" 2>/dev/null || true
fi
wait "$qemu_pid" || true
qemu_pid=

if rg -q '^QEMU_SHELL_READY\r?$' "$log"; then
    echo "shell_uart=PASS"
    exit 0
fi

tail -40 "$log" >&2
echo "shell_uart=FAIL" >&2
exit 1
