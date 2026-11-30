#!/bin/sh
# The only maintenance action started at boot. No SSH/TCP service startup.
ROOT=${RM_MAINT_ROOT:-}
. "$ROOT/etc/rm-maint/common.sh"
if mkdir "$STATE/wifi.once" 2>/dev/null; then
    exec sh "$BASE/wifi.sh" >> "$STATE/wifi.log" 2>&1
fi
