#!/bin/sh
if [ -c /dev/ttyGS1 ]; then
    exec /bin/sh /etc/robomaster/bin/mc02-usb-ncm/usb-console.sh
fi
