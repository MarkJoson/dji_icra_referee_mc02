#!/bin/sh
SRC_APP_BIN_PATH=/tmp/file2.bin
DST_APP_BIN_PATH=/usr/bin/wifiapp
SRC_ERRNO_CSV_PATH=/tmp/file3.bin
DST_ERRNO_CSV_PATH=/etc/robomaster/config/module_state_errno.csv


CONFIG_APP_MD5_PATH=/etc/robomaster/config/appmd5

    if [ -f "$DST_ERRNO_CSV_PATH" ]; then
        echo "copy errno csv"
        cp $SRC_ERRNO_CSV_PATH $DST_ERRNO_CSV_PATH
    fi

    if [ -f "$SRC_APP_BIN_PATH" ]; then
        echo "copy app."
        chmod +x $SRC_APP_BIN_PATH
        cp $SRC_APP_BIN_PATH $DST_APP_BIN_PATH
        echo "save md5sum."
        md5sum $DST_APP_BIN_PATH |awk '{print $1}'|xargs echo > $CONFIG_APP_MD5_PATH
        echo "success."
    else
        echo "$SRC_APP_BIN_PATH is not exist."
    fi