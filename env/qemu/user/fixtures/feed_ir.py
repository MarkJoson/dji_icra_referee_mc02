#!/usr/bin/env python3
"""Inject 8-byte IR records into the harness rm_gpio_ir FIFO.

Record layout expected by wifiapp IR_UpdateData()/IR_GetCode():
    [type=1][0][0][0][b0][b1][b2][crc8]
where b0..b2 are the 24-bit NEC code (big-endian as read by the guest) and the
last byte is CRC8(poly 0x8C, init 0x77) over b0..b2; verify_crc8() rejects a
record with a bad trailing byte.  type=2 is a repeat record.

Modes:
  --code 0x123456          build a type-1 record with a valid CRC
  --repeat                 send a type-2 record
  --hex FILE               each line is hex bytes; complete 8-byte records are
                           written verbatim (pcap-like vectors)
  --count N --interval S   repeat the generated record N times
"""
import argparse
import os
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from feed_frame import crc8  # noqa: E402


def record(code):
    b = bytes([(code >> 16) & 0xFF, (code >> 8) & 0xFF, code & 0xFF])
    return bytes([1, 0, 0, 0]) + b + bytes([crc8(b)])


def repeat_record():
    return bytes([2, 0, 0, 0, 0, 0, 0, 0])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--fifo", default="build/env/qemu-user/qemu_out/rm_ir_fifo")
    ap.add_argument("--code", type=lambda s: int(s, 0), default=0xFFA25D)
    ap.add_argument("--repeat", action="store_true")
    ap.add_argument("--hex")
    ap.add_argument("--count", type=int, default=1)
    ap.add_argument("--interval", type=float, default=0.1)
    ap.add_argument("--open-timeout", type=float, default=3.0)
    a = ap.parse_args()

    if a.hex:
        data = b""
        with open(a.hex) as f:
            for line in f:
                line = line.split("#", 1)[0].strip().replace(" ", "")
                if line:
                    data += bytes.fromhex(line)
        if len(data) % 8:
            sys.exit("hex file is not a multiple of 8 bytes")
        recs = [data[i:i + 8] for i in range(0, len(data), 8)]
    elif a.repeat:
        recs = [repeat_record() for _ in range(a.count)]
    else:
        recs = [record(a.code) for _ in range(a.count)]

    deadline = time.time() + a.open_timeout
    try:
        while True:
            try:
                fd = os.open(a.fifo, os.O_WRONLY)
                break
            except OSError:
                if time.time() > deadline:
                    raise
                time.sleep(0.05)
    except OSError as e:
        sys.exit("open %s: %s" % (a.fifo, e))
    try:
        for i, r in enumerate(recs):
            os.write(fd, r)
            print("wrote %s" % r.hex(), flush=True)
            if i + 1 < len(recs):
                time.sleep(a.interval)
    finally:
        os.close(fd)
    return 0


if __name__ == "__main__":
    sys.exit(main())
