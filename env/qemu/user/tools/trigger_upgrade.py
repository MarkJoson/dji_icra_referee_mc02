#!/usr/bin/env python3
"""Drive the loader's 0x82 upgrade-data handler to emit 0x1502 status frames.

The handler expects the 12-byte per-boot token (FUN_00407e80) at frame offset
0x112 and a data chunk at 0x22.  The token is recoverable from a 0x80 status
frame (bytes [0x16:0x22]); the harness captures those on 62101/62222.

Usage: trigger_upgrade.py <status-glob> [--port 60000] [--wait 2]
Exit 0 if a 0x82 reply and/or a 0x1502 status frame was observed.
"""
import argparse
import glob
import os
import select
import socket
import sys
import time

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, _HERE)
sys.path.insert(0, os.path.join(os.path.dirname(_HERE), "fixtures"))
import feed_frame  # noqa: E402


def last_status_frame(pattern):
    frames = []
    files = sorted(glob.glob(pattern))
    for f in files:
        try:
            for line in open(f):
                h = line.split()[-1]
                b = bytes.fromhex(h)
                if len(b) >= 0x22 and b[0] == 0x5A and (b[11] | b[12] << 8) == 0x80:
                    frames.append(b)
        except (ValueError, OSError):
            pass
    if not frames:
        return None
    return frames[-1]


def parse(buf, out):
    while True:
        i = buf.find(b"\x5a")
        if i < 0:
            return b""
        buf = buf[i:]
        if len(buf) < 16:
            return buf
        ln = buf[1] | (buf[2] << 8)
        if ln > 0x1F0:
            buf = buf[1:]
            continue
        total = ln + 16
        if len(buf) < total:
            return buf
        cand = buf[:total]
        if feed_frame.crc8(cand[:13]) == cand[13] and \
           feed_frame.crc16(cand[:-2]) == (cand[-2] | cand[-1] << 8):
            out.append((cand[11] | cand[12] << 8, cand))
            buf = buf[total:]
        else:
            buf = buf[1:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("status_glob")
    ap.add_argument("--port", type=int, default=60000)
    ap.add_argument("--wait", type=float, default=2.0)
    a = ap.parse_args()

    frame = last_status_frame(a.status_glob)
    if frame is None:
        print("no 0x80 status frame to source token from")
        return 1
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.bind(("127.0.0.1", 0))
    # try the plausible token windows in the status frame; first accepted wins
    for off in (0x16, 0x18, 0x14, 0x1a):
        tok = frame[off:off + 12]
        payload = bytearray(0x112)
        for i in range(0x12, 0x102):
            payload[i] = 0xAA      # upgrade chunk (256 bytes max)
        payload[0x102:0x10E] = tok
        f = feed_frame.frame(0x82, bytes(payload), robot=(0xFF, 0xFF), recv=(0xFF, 0xFF))
        s.sendto(f, ("127.0.0.1", a.port))
        print("sent 0x82 token@%#x %s len=%d" % (off, tok.hex(), len(f)))
        time.sleep(0.2)

    s.setblocking(False)
    buf, replies = b"", []
    deadline = time.time() + a.wait
    while time.time() < deadline:
        r, _, _ = select.select([s], [], [], 0.05)
        if r:
            data, src = s.recvfrom(4096)
            buf += data
            before = len(replies)
            buf = parse(buf, replies)
            for cmd, cand in replies[before:]:
                print("REPLY cmd=0x%04x %s" % (cmd, cand.hex()))
    hit1502 = False
    for g in glob.glob(a.status_glob):
        try:
            for line in open(g):
                b = bytes.fromhex(line.split()[-1])
                if len(b) >= 13 and b[0] == 0x5A and (b[11] | b[12] << 8) == 0x1502:
                    hit1502 = True
        except (ValueError, OSError):
            pass
    print("0x1502=%s replies=%d" % (hit1502, len(replies)))
    return 0 if (hit1502 or replies) else 1


if __name__ == "__main__":
    sys.exit(main())
