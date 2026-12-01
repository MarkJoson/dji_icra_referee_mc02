#!/usr/bin/env python3
"""Send validated 0x5A protocol frames to a guest svrsock.

Vectors follow RMTools protocol_crypto.md: CRC8(poly 0x8C, init 0x77) over
header[0..13), CRC16(poly 0x8408, init 0x1862) over header+payload, both LE.

Default (no options) keeps the original smoke behaviour: send query 0x80,
data 0x82, query 0x80 to 127.0.0.1:60000.

Options:
  PORT                 target UDP port (default 60000; 60001 = wifiapp)
  --cmd N              send only command N (repeat with --count)
  --payload HEX        payload bytes for --cmd
  --count N            repetitions (default 1 with --cmd)
  --wait SEC           collect replies and print parsed reply frames
  --expect-cmd N       exit 0 only if a reply with command N was received
"""
import argparse
import select
import socket
import struct
import sys
import time


def crc8(data):
    tab = []
    for i in range(256):
        c = i
        for _ in range(8):
            c = (c >> 1) ^ 0x8C if c & 1 else c >> 1
        tab.append(c)
    w = 0x77
    for b in data:
        w = tab[w ^ b]
    return w


def crc16(data):
    tab = []
    for i in range(256):
        w = i
        for _ in range(8):
            w = (w >> 1) ^ 0x8408 if w & 1 else w >> 1
        tab.append(w)
    w = 0x1862
    for b in data:
        w = (w >> 8) ^ tab[(w ^ b) & 0xFF]
    return w


def frame(cmd, payload=b"", robot=(0xFF, 0xFF), recv=(0xFF, 0xFF), sender=(0x81, 0x00)):
    h = bytearray([0x5A, len(payload) & 0xFF, (len(payload) >> 8) & 0xFF, 0, 0,
                   robot[0], robot[1], recv[0], recv[1], sender[0], sender[1],
                   cmd & 0xFF, (cmd >> 8) & 0xFF])
    h.append(crc8(h))
    body = bytes(h) + payload
    return body + struct.pack("<H", crc16(body))


def parse(buf, out):
    while True:
        i = buf.find(b"\x5a")
        if i < 0:
            return b""
        buf = buf[i:]
        if len(buf) < 16:
            return buf
        length = buf[1] | (buf[2] << 8)
        if length > 0x1F0:
            buf = buf[1:]
            continue
        total = length + 16
        if len(buf) < total:
            return buf
        cand = buf[:total]
        if crc8(cand[:13]) == cand[13] and crc16(cand[:-2]) == (cand[-2] | cand[-1] << 8):
            out.append((cand[11] | cand[12] << 8, cand))
            buf = buf[total:]
        else:
            buf = buf[1:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("port", nargs="?", type=int, default=60000)
    ap.add_argument("--cmd", type=lambda s: int(s, 0))
    ap.add_argument("--payload", default="")
    ap.add_argument("--count", type=int, default=1)
    ap.add_argument("--wait", type=float, default=0.0)
    ap.add_argument("--expect-cmd", type=lambda s: int(s, 0))
    a = ap.parse_args()

    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.bind(("127.0.0.1", 0))
    sent = []
    if a.cmd is not None:
        payload = bytes.fromhex(a.payload.replace(" ", ""))
        for _ in range(a.count):
            f = frame(a.cmd, payload)
            sent.append(f)
            s.sendto(f, ("127.0.0.1", a.port))
            time.sleep(0.05)
    else:
        f1 = frame(0x0080)
        f2 = frame(0x0082, b"\x01\x02\x03", robot=(0, 0), recv=(1, 0))
        assert f1.hex() == "5a00000000ffffffff810080007c32e2", f1.hex()
        assert f2.hex() == "5a030000000000010081008200260102038606", f2.hex()
        for f in (f1, f2, f1):
            sent.append(f)
            s.sendto(f, ("127.0.0.1", a.port))
            time.sleep(0.05)
    print("sent", a.port, " ".join(f.hex() for f in sent))

    if not a.wait:
        return 0
    s.setblocking(False)
    buf, replies = b"", []
    deadline = time.time() + a.wait
    while time.time() < deadline:
        r, _, _ = select.select([s], [], [], 0.05)
        if not r:
            continue
        data, src = s.recvfrom(4096)
        print("rx", src, data.hex())
        buf += data
        before = len(replies)
        buf = parse(buf, replies)
        for cmd, f in replies[before:]:
            print("REPLY cmd=0x%04x len=%d %s" % (cmd, len(f), f.hex()))
    if a.expect_cmd is not None:
        hit = any(cmd == a.expect_cmd for cmd, _ in replies)
        print("expect 0x%04x: %s" % (a.expect_cmd, "PASS" if hit else "FAIL"))
        return 0 if hit else 1
    return 0 if replies else 1


if __name__ == "__main__":
    sys.exit(main())
