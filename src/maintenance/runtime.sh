#!/bin/sh
ROOT=${RM_MAINT_ROOT:-}
. "$ROOT/etc/rm-maint/common.sh"

if ! mkdir "$STATE/runtime.lock" 2>/dev/null; then
    if owned_alive runtime; then exit 0; fi
    rmdir "$STATE/runtime.lock" 2>/dev/null || exit 1
    mkdir "$STATE/runtime.lock" 2>/dev/null || exit 1
fi
record_pid runtime $$
trap 'rm -f "$STATE/runtime.pid"; rmdir "$STATE/runtime.lock"' EXIT
trap 'exit 1' HUP INT TERM

# Preserve existing SSH listeners, configuration and host identity.
if listening 22; then
    status ssh existing_listener
else
    host_key=$ROOT/etc/ssh/ssh_host_rsa_key
    mkdir -p "$ROOT/var/empty"
    chmod 700 "$ROOT/var/empty"
    if [ ! -e "$host_key" ]; then
        ssh-keygen -q -N '' -t rsa -b 2048 -f "$host_key" >> "$STATE/ssh.log" 2>&1 || status ssh host_key_failed
    fi
    if [ -s "$host_key" ] && "$ROOT/usr/sbin/sshd" -t -f "$ROOT/etc/ssh/sshd_config" >> "$STATE/ssh.log" 2>&1; then
        if listening 22; then
            status ssh existing_listener
        else
            "$ROOT/usr/sbin/sshd" -D -e -f "$ROOT/etc/ssh/sshd_config" </dev/null >> "$STATE/ssh.log" 2>&1 &
            record_pid ssh $!
            if wait_listener ssh 22; then status ssh started; else status ssh start_failed; fi
        fi
    else
        status ssh validation_failed
    fi
fi

if owned_alive tcp && listening 60012; then
    status tcp already_running
elif listening 60012; then
    status tcp port_in_use
else
    "$BASE/bin/socat" TCP4-LISTEN:60012,bind=0.0.0.0,reuseaddr,fork,max-children=4 EXEC:/bin/ash,stderr </dev/null >> "$STATE/tcp.log" 2>&1 &
    record_pid tcp $!
    if wait_listener tcp 60012; then status tcp started; else status tcp start_failed; fi
fi

# Network setup is attempted only once per boot, including repeated installs.
sh "$BASE/boot-wifi.sh"
status runtime finished
