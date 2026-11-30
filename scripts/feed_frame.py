#!/usr/bin/env python3
"""Send validated 0x5A protocol frames to the guest svrsock (127.0.0.1:60000).

Vectors follow RMTools protocol_crypto.md: CRC8(poly 0x8C, init 0x77) over
header[0..13), CRC16(poly 0x8408, init 0x1862) over header+payload, both LE.
"""
import socket, struct, sys, time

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

def main():
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 60000
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    f1 = frame(0x0080)
    f2 = frame(0x0082, b"\x01\x02\x03", robot=(0, 0), recv=(1, 0))
    assert f1.hex() == "5a00000000ffffffff810080007c32e2", f1.hex()
    assert f2.hex() == "5a030000000000010081008200260102038606", f2.hex()
    for f in (f1, f2, f1):
        s.sendto(f, ("127.0.0.1", port))
        time.sleep(0.05)
    print("sent", port, f1.hex(), f2.hex())

if __name__ == "__main__":
    main()
