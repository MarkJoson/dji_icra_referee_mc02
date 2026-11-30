#!/bin/sh
ROOT=${RM_MAINT_ROOT:-}
. "$ROOT/etc/rm-maint/common.sh"

app_identity() {
    for p in "$PROC"/[0-9]*; do
        [ -r "$p/comm" ] || continue
        [ "$(cat "$p/comm")" = wifiapp ] || continue
        printf '%s:%s\n' "${p##*/}" "$(stamp "${p##*/}")"
    done
}

# Any unidentified manager is a reason to skip, including placeholder SSIDs.
wireless_free() {
    [ -d "$ROOT/sys/class/net/wlan0" ] || { reason=no_interface; return 1; }
    link=$(iw dev wlan0 link 2>/dev/null) || { reason=unknown_link; return 1; }
    case "$link" in
        *'Connected to '*) reason=already_connected; return 1 ;;
        'Not connected.'*) ;;
        *) reason=unknown_link; return 1 ;;
    esac
    for p in "$PROC"/[0-9]*; do
        [ -r "$p/comm" ] || continue
        name=$(cat "$p/comm" 2>/dev/null) || { reason=unknown_process; return 1; }
        case "$name" in
            wpa_supplicant|udhcpc|dhclient|dhcpcd|hostapd|wpa_cli|iwd|connmand|NetworkManager|netifd)
                # Conservatively reserve the radio even if arguments name another
                # interface: wrappers/config files can hide interface ownership.
                reason=manager_present; return 1 ;;
        esac
        # BusyBox applets may have 'busybox' or a wrapper name in /proc/comm.
        if [ -r "$p/cmdline" ]; then
            args=$(tr '\000' ' ' < "$p/cmdline") || { reason=unknown_process; return 1; }
            case "$args" in
                *wpa_supplicant*|*udhcpc*|*dhclient*|*dhcpcd*|*hostapd*|*wpa_cli*) reason=manager_present; return 1 ;;
            esac
        fi
    done
    # An existing address may belong to an unrecognised static configuration.
    addr=$(ip -4 addr show dev wlan0 2>/dev/null) || { reason=unknown_address; return 1; }
    case "$addr" in *'inet '*) reason=existing_address; return 1 ;; esac
    return 0
}

status wifi waiting_for_app
elapsed=0
stable=0
previous=
while [ "$elapsed" -lt 120 ]; do
    current=$(app_identity)
    if [ -n "$current" ] && [ "$current" = "$previous" ]; then
        stable=$((stable + 1))
    else
        stable=0
    fi
    previous=$current
    if [ "$stable" -ge 5 ]; then break; fi
    sleep 1
    elapsed=$((elapsed + 1))
done
[ "$stable" -ge 5 ] || { status wifi app_timeout; exit 0; }
sleep 30
[ "$(app_identity)" = "$previous" ] || { status wifi app_changed; exit 0; }
wireless_free || { status wifi "skipped_$reason"; exit 0; }
[ -s "$BASE/wpa.conf" ] || { status wifi missing_config; exit 1; }
# Repeat immediately before starting. There is no cooperative vendor lock;
# this intentionally does not promise atomic exclusion against vendor startup.
wireless_free || { status wifi "skipped_$reason"; exit 0; }
ifconfig wlan0 up || { status wifi interface_failed; exit 1; }
wpa_supplicant -D nl80211 -i wlan0 -c "$BASE/wpa.conf" </dev/null >> "$STATE/wpa.log" 2>&1 &
record_pid wpa $!
sleep 1
owned_alive wpa || { status wifi supplicant_failed; exit 1; }
# Never start a second DHCP client if the vendor started one meanwhile.
for p in "$PROC"/[0-9]*; do
    [ -r "$p/comm" ] || continue
    case "$(cat "$p/comm")" in
        udhcpc|dhclient|dhcpcd) status wifi using_existing_dhcp; exit 0 ;;
    esac
done
udhcpc -f -i wlan0 -t 1 -T 1 -A 5 -R -H Robot_1 </dev/null >> "$STATE/dhcp.log" 2>&1 &
record_pid dhcp $!
status wifi connection_requested
# No retry loop or manager supervision. The vendor may take over at any time.
