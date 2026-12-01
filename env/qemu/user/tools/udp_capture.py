#!/usr/bin/env python3
"""Capture loader status pushes on host loopback (127.0.0.1:62101/62222).

The loader copy is binary-patched 192.168.1.2 -> 127.0.0.1 so status frames
land on the host even though qemu-user 8.2 has no -netdev slirp.  Each datagram
is appended as `<time> <src> <hex>` to <out>/status_<port>.log; parsed frame
commands are summarised on stdout.
"""
import argparse
import os
import select
import socket
import sys
import time

MAGIC = 0x5A


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--ports", nargs="+", type=int, default=[62101, 62222])
    ap.add_argument("--seconds", type=float, default=0)
    a = ap.parse_args()

    socks = []
    files = {}
    for port in a.ports:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        s.bind(("127.0.0.1", port))
        s.setblocking(False)
        socks.append(s)
        files[s] = open(os.path.join(a.out, "status_%d.log" % port), "a", buffering=1)

    deadline = time.time() + a.seconds if a.seconds else None
    frames = 0
    while True:
        if deadline and time.time() > deadline:
            break
        r, _, _ = select.select(socks, [], [], 0.1)
        for s in r:
            data, src = s.recvfrom(4096)
            port = s.getsockname()[1]
            files[s].write("%.3f %s:%d %s\n" % (time.time(), src[0], src[1], data.hex()))
            cmd = "-"
            if len(data) >= 13 and data[0] == MAGIC:
                cmd = "0x%04x" % (data[11] | (data[12] << 8))
                frames += 1
            print("status port=%d cmd=%s len=%d" % (port, cmd, len(data)), flush=True)
    for f in files.values():
        f.close()
    for s in socks:
        s.close()
    print("capture done frames=%d" % frames)
    return 0


if __name__ == "__main__":
    sys.exit(main())
