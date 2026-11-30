#!/bin/sh
# RMDump side-install: keep /usr/bin/wifiapp (and its appmd5) untouched.
# Install a persistent copy of the dumper and run it in the background in
# coexist mode.  No boot hook: each use is triggered by another firmware flash.
# RMTool keeps working the whole time.
SRC_APP_BIN_PATH=/tmp/file2.bin
RMDUMP=/usr/bin/rmdump
SRC_ERRNO_CSV_PATH=/tmp/file3.bin
DST_ERRNO_CSV_PATH=/etc/robomaster/config/module_state_errno.csv

if [ -f "$DST_ERRNO_CSV_PATH" ] && [ -f "$SRC_ERRNO_CSV_PATH" ]; then
    echo "copy errno csv"
    cp "$SRC_ERRNO_CSV_PATH" "$DST_ERRNO_CSV_PATH"
fi

if [ -f "$SRC_APP_BIN_PATH" ]; then
    echo "install rmdump side binary."
    chmod +x "$SRC_APP_BIN_PATH"
    cp "$SRC_APP_BIN_PATH" "$RMDUMP"
    chmod +x "$RMDUMP"
else
    echo "$SRC_APP_BIN_PATH is not exist."
    exit 1
fi

echo "success."
echo "start dumper in background."
( sleep 2; RMD_COEXIST=1 /usr/bin/rmdump >>/tmp/rmdump.log 2>&1 ) &
