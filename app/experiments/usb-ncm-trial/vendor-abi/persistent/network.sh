#!/bin/sh
set -eu
umask 077

# Give the application time to open ttyGS0. USB management still starts
# when the application or Wi-Fi is unavailable.
attempt=0
while ! pidof wifiapp >/dev/null && [ "$attempt" -lt 20 ]; do
    sleep 1
    attempt=$((attempt + 1))
done

ip addr add 192.168.77.1/30 dev usb0
ip link set dev usb0 up
touch /tmp/mc02-usb-ncm-udhcpd.leases
exec udhcpd -f /etc/robomaster/bin/mc02-usb-ncm/udhcpd.conf
