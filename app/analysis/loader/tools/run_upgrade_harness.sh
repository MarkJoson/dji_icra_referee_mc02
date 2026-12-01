#!/bin/bash
# Launch golden rm_deamon inside a bwrap sandbox with private /tmp and serial devd.
set -u
HERE=$(cd "$(dirname "$0")" && pwd)
MC02_ROOT=$(cd "$HERE/../../../.." && pwd)
. "$MC02_ROOT/env/env.sh"
R=${R:-/tmp/rmtest_rootfs}
CTL=${CTL:-/tmp/rmctl2}
TMPD=${TMPD:-/tmp/rmrun2}
LOG=${LOG:-/tmp/rmtest.log}
mkdir -p "$CTL" "$TMPD"
exec bwrap --bind "$R" / \
  --ro-bind /usr/libexec/qemu-binfmt /usr/libexec/qemu-binfmt \
  --ro-bind /usr/bin/qemu-mips /usr/bin/qemu-mips \
  --ro-bind /usr/lib/x86_64-linux-gnu /usr/lib/x86_64-linux-gnu \
  --ro-bind /lib/x86_64-linux-gnu /lib/x86_64-linux-gnu \
  --ro-bind /lib64 /lib64 \
  --ro-bind /usr/bin/python3.12 /usr/bin/python3 \
  --ro-bind /usr/lib/python3.12 /usr/lib/python3.12 \
  --ro-bind "$MC02_BUILD_APP/rm_devd.py" /rm_devd.py \
  --bind "$CTL" /ctl --bind "$TMPD" /tmp --proc /proc \
  --setenv RM_WIFI 1 --setenv RM_STAY 1 --dev /dev \
  -- /bin/sh -c 'python3 -I /rm_devd.py / --ctl /ctl/devd.sock --log /ctl/devd.log & sleep 1; exec /usr/bin/rm_deamon'
