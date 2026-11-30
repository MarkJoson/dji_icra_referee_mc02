#!/bin/sh
# Enable the maintenance console for this boot using the existing second ACM.
set -eu
umask 077

inittab=/etc/inittab
entry='ttyGS1::askfirst:/bin/ash -i'

if [ ! -c /dev/ttyGS1 ]; then
    echo 'ttyGS1 is absent. Boot with the dual ACM gadget first.' >&2
    exit 1
fi
if [ "$(cat /proc/1/comm)" != init ] ||
   [ "$(readlink /proc/1/exe)" != /bin/busybox ]; then
    echo 'BusyBox init is required.' >&2
    exit 1
fi
[ -f "$inittab" ] && [ ! -L "$inittab" ] || exit 1

lock=/tmp/mc02-usb-console.lock
mkdir "$lock" || exit 1
overlay=$lock/inittab
mounted=0
finish() {
    status=$?
    if [ "$status" -ne 0 ] && [ "$mounted" = 1 ]; then
        umount "$inittab" || :
    fi
    rm -f "$overlay"
    rmdir "$lock"
    exit "$status"
}
trap finish EXIT

if grep -Fxq "$entry" "$inittab"; then
    echo 'ttyGS1 already has the maintenance console configured.'
    exit 0
fi
if grep -Eq '^[[:space:]]*(/dev/)?ttyGS1:' "$inittab"; then
    echo 'ttyGS1 already has a different init entry.' >&2
    exit 1
fi

cat "$inittab" >"$overlay"
printf '\n%s\n' "$entry" >>"$overlay"
# A bind mount uses the /tmp copy for this boot. The on-disk file stays intact.
mount -o bind "$overlay" "$inittab"
mounted=1
kill -HUP 1
echo 'ttyGS1 console enabled for this boot. Open the second COM port and press Enter.'
