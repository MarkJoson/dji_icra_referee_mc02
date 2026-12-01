#!/usr/bin/env python3
"""Speak the loader's 0x5A protocol over the harness serial PTY, or hex-dump it.

The harness bridges /dev/ttyATH0 (guest) to /tmp/rmfull_ptyB (host).  Writing
to that slave reaches the loader's com_uart1_read(); everything the loader
writes comes back on the same slave.

Modes:
  --send-frame 0x80        send a valid 15-byte query frame (feed_frame.frame)
  --send-hex 5a00...       send raw bytes
  --listen SECONDS         hex-dump + parse received frames for SECONDS
  --delay SECONDS          wait before sending (default 1.0 when listening)
  --log PATH               also append the hex dump to PATH

Exit status: 0 if bytes were sent, 1 on open/send failure.
"""
import argparse
import os
import select
import sys
import time

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, _HERE)
sys.path.insert(0, os.path.join(os.path.dirname(_HERE), "fixtures"))
import feed_frame  # noqa: E402

MAGIC = 0x5A


def crc8_ok(buf):
    return len(buf) >= 14 and feed_frame.crc8(buf[:13]) == buf[13]


def crc16_ok(buf):
    if len(buf) < 16:
        return False
    body, crc = buf[:-2], buf[-2] | (buf[-1] << 8)
    return feed_frame.crc16(body) == crc


def parse_frames(buf, sink):
    """Extract complete 0x5A frames; returns (frames, remainder)."""
    frames = []
    while True:
        i = buf.find(b"\x5a")
        if i < 0:
            return frames, b""
        if i:
            buf = buf[i:]
        if len(buf) < 14:
            return frames, buf
        length = buf[1] | (buf[2] << 8)
        if length > 0x1F0:
            buf = buf[1:]
            continue
        total = 16 + length
        if len(buf) < total:
            return frames, buf
        cand = buf[:total]
        if crc8_ok(cand) and crc16_ok(cand):
            cmd = cand[11] | (cand[12] << 8)
            frames.append((cmd, cand))
            sink.append("FRAME cmd=0x%04x len=%d %s" % (cmd, total, cand.hex()))
            buf = buf[total:]
        else:
            buf = buf[1:]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--pty", default="/tmp/rmfull_ptyB")
    ap.add_argument("--send-frame", type=lambda s: int(s, 0))
    ap.add_argument("--send-hex")
    ap.add_argument("--listen", type=float, default=0.0)
    ap.add_argument("--delay", type=float)
    ap.add_argument("--count", type=int, default=1)
    ap.add_argument("--upgrade-after-query", action="store_true",
                    help="on the first 0x80 reply, send 0x82 token probes")
    ap.add_argument("--interval", type=float, default=0.2)
    ap.add_argument("--log")
    a = ap.parse_args()

    payload = None
    if a.send_frame is not None:
        payload = feed_frame.frame(a.send_frame)
    elif a.send_hex:
        payload = bytes.fromhex(a.send_hex.replace(" ", ""))

    if a.delay is None:
        a.delay = 1.0 if a.listen else 0.0

    logf = open(a.log, "a", buffering=1) if a.log else None

    def emit(line):
        print(line, flush=True)
        if logf:
            logf.write("%.3f %s\n" % (time.time(), line))

    try:
        fd = os.open(a.pty, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    except OSError as e:
        emit("open %s: %s" % (a.pty, e))
        return 1

    start = time.time()
    sends = a.count if payload is not None else 0
    next_send = start + a.delay
    deadline = start + max(a.listen, a.delay + sends * a.interval + 0.5)
    sent = 0
    probed = False
    buf = b""
    frames = []
    hang = []
    while time.time() < deadline:
        if sends > 0 and time.time() >= next_send:
            os.write(fd, payload)
            emit("SENT %s" % payload.hex())
            sends -= 1
            sent += 1
            next_send += a.interval
        r, _, _ = select.select([fd], [], [], 0.05)
        if fd in r:
            try:
                chunk = os.read(fd, 4096)
            except BlockingIOError:
                continue
            if chunk:
                emit("RX %s" % chunk.hex())
                buf += chunk
                new, buf = parse_frames(buf, hang)
                frames.extend(new)
                if a.upgrade_after_query and not probed:
                    for _cmd, full in new:
                        if _cmd != 0x0080 or len(full) < 0x24:
                            continue
                        tok = full[0x16:0x22]
                        for _off in range(0x100, 0x140, 2):
                            pay = bytearray(0x1E0)
                            for _i in range(0x12, 0x1D0):
                                pay[_i] = 0xAA
                            pay[_off - 0xe:_off - 0xe + 12] = tok
                            pf = feed_frame.frame(0x82, bytes(pay), robot=(0xFF, 0xFF),
                                                 recv=(0xFF, 0xFF))
                            os.write(fd, pf)
                            emit("UPGRADE_PROBE tok@%#x %s" % (_off, tok.hex()))
                            time.sleep(0.02)
                        probed = True
                        break
        if a.listen and time.time() - start >= a.delay and frames and not payload:
            # keep listening a little after the first reply
            deadline = min(deadline, time.time() + (1.5 if a.upgrade_after_query else 0.5))
    for line in hang:
        emit(line)
    if logf:
        logf.close()
    os.close(fd)
    emit("DONE sent=%d frames=%d" % (sent, len(frames)))
    return 0 if (sent or frames) else 1


if __name__ == "__main__":
    sys.exit(main())
