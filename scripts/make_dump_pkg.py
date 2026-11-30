#!/usr/bin/env python3
"""Build the RMDump rootfs-return firmware .encx for MC02.

Payload layout (MC02 update container, 32-byte table + concatenated files):
    u32 magic=0x899a1bcd, u32 version=1, u32 total_len_after_table,
    u32 update.sh size, u32 file2 (dumper) size, u32 file3 (errno csv) size,
    2 x u32 zero, then update.sh || dumper || csv

Outer IMAGE_HEADER is taken from the stock MC02 package (keeps format/version/
hardware_code), with size, plaintext digest and CRC refreshed by pack_encx.py.

Usage: python3 -I make_dump_pkg.py [--dumper ELF] [--csv CSV] [--out OUT]
"""
import argparse
import hashlib
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes

ROOT = Path(__file__).resolve().parent.parent
KEY = bytes.fromhex("91709ad326672ac382b66927e6d88421")
TEMPLATE = ROOT.parent.parent / "裁判系统固件" / "FQ1702_MC02_v07.00.00.18_20211122.encx"
DEFAULT_OUT = ROOT / "build" / "dump_pkg" / "FQ1702_MC02_v07.00.00.18_RMDump.encx"
CSV = ROOT.parent / "out" / "MC02_v07.00.00.18_components" / "module_state_errno.csv"
SCRIPT = ROOT / "src" / "dumper" / "update.sh"
DUMPER = ROOT / "build" / "dump_pkg" / "dumper.elf"


def aes_cbc_zero_iv(data: bytes) -> bytes:
    dec = Cipher(algorithms.AES(KEY), modes.CBC(b"\0" * 16)).decryptor()
    out = bytearray()
    for off in range(0, len(data), 256):
        chunk = data[off:off + 256]
        dec = Cipher(algorithms.AES(KEY), modes.CBC(b"\0" * 16)).decryptor()
        out += dec.update(chunk) + dec.finalize()
    return bytes(out)


def crc16(data: bytes) -> int:
    tab = []
    for i in range(256):
        w = i
        for _ in range(8):
            w = (w >> 1) ^ (0x8408 if w & 1 else 0)
        tab.append(w & 0xFFFF)
    w = 0x1862
    for b in data:
        w = (w >> 8) ^ tab[(w ^ b) & 0xFF]
    return w


def template_header(template: Path) -> bytes:
    with tempfile.NamedTemporaryFile(prefix="rmd_tpl_", suffix=".bin", delete=False) as tf:
        out = Path(tf.name)
    try:
        subprocess.run(
            [sys.executable, "-I", str(ROOT.parent / "decrypt_encx.py"),
             str(template), str(out)],
            check=True, capture_output=True,
        )
        head = out.read_bytes()[:84]
    finally:
        out.unlink(missing_ok=True)
    hw = struct.unpack_from("<I", head, 28)[0]
    if hw != 0x01000100:
        raise SystemExit(f"template hardware_code {hw:#x} is not MC02")
    return head


def build_payload(script: bytes, dumper: bytes, csv: bytes) -> bytes:
    body = script + dumper + csv
    table = struct.pack(">8I", 0x899A1BCD, 1, len(body), len(script), len(dumper), len(csv), 0, 0)
    assert len(table) == 32
    return table + body


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dumper", type=Path, default=DUMPER)
    ap.add_argument("--csv", type=Path, default=CSV)
    ap.add_argument("--script", type=Path, default=SCRIPT)
    ap.add_argument("--template", type=Path, default=TEMPLATE)
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    a = ap.parse_args()

    for p in (a.dumper, a.csv, a.script, a.template):
        if not p.is_file():
            raise SystemExit(f"missing input: {p}")
    script, dumper, csv = a.script.read_bytes(), a.dumper.read_bytes(), a.csv.read_bytes()
    if not script.startswith(b"#!/bin/sh\n"):
        raise SystemExit("update.sh does not start with #!/bin/sh")
    if dumper[:4] != b"\x7fELF":
        raise SystemExit("dumper is not an ELF file")
    if not script or len(script) > 0x10000:
        raise SystemExit("update.sh size out of range")
    payload = build_payload(script, dumper, csv)
    header = bytearray(template_header(a.template))
    struct.pack_into("<I", header, 24, len(payload))
    header[48:80] = hashlib.md5(payload).digest() + b"\0" * 16
    struct.pack_into("<H", header, 82, crc16(bytes(header[:82])))
    blob = bytes(header) + payload

    a.out.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(prefix="rmd_blob_", suffix=".bin", delete=False) as tf:
        tf.write(blob)
        blob_path = Path(tf.name)
    try:
        subprocess.run(
            [sys.executable, "-I", str(ROOT / "scripts" / "pack_encx.py"),
             str(blob_path), str(a.out)],
            check=True,
        )
    finally:
        blob_path.unlink(missing_ok=True)

    dec = ROOT / "build" / "dump_pkg" / "roundtrip.bin"
    subprocess.run(
        [sys.executable, "-I", str(ROOT.parent / "decrypt_encx.py"),
         str(a.out), str(dec)],
        check=True,
        capture_output=True,
    )
    if dec.read_bytes() != blob:
        raise SystemExit("encx roundtrip mismatch")
    dec.unlink()
    print(f"ok: {a.out}")
    print(f"    payload={len(payload)} (script {len(script)}, dumper {len(dumper)}, csv {len(csv)})")
    print(f"    md5(payload)={hashlib.md5(payload).hexdigest()}")
    print(f"    encx={a.out.stat().st_size} bytes, header hw=0x01000100")
    return 0


if __name__ == "__main__":
    sys.exit(main())
