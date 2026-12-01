#!/usr/bin/env python3
"""Extract defined symbols from readelf -Ws text into a TSV file.

Input : golden/abi_readelf_-Ws.txt (readelf -Ws output)
Output: src/symbols.tsv with columns: addr, size, type, bind, name

A symbol is considered defined when its Ndx column is not UND.  ABS and
section-index symbols are therefore included.  The address is normalised to
lower-case 0x hex, size stays decimal.
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

#  Num:    Value  Size Type    Bind   Vis      Ndx Name
#      1: 00442cb8     8 FUNC    GLOBAL DEFAULT   13 module_state_errno_self_loop
#     11: 00000000     0 FUNC    GLOBAL DEFAULT  UND __floatsidf@GCC_3.0 (2)
#      0: 00000000     0 NOTYPE  LOCAL  DEFAULT  UND
SYM_RE = re.compile(
    r"^\s*(\d+):\s+([0-9a-fA-F]+)\s+(0x[0-9a-fA-F]+|\d+)\s+"
    r"(\S+)\s+(\S+)\s+(\S+)\s+(\S+)"
    r"(?:\s+(.*?))?\s*$"
)
VERSION_INDEX_RE = re.compile(r"\s+\(\d+\)$")


def parse_size(token: str) -> int:
    return int(token, 16) if token.lower().startswith("0x") else int(token, 10)


def parse_symbols(text: str) -> list[tuple[str, int, str, str, str]]:
    """Return (addr, size, type, bind, name) for every defined symbol."""
    symbols: list[tuple[str, int, str, str, str]] = []
    for line in text.splitlines():
        m = SYM_RE.match(line)
        if not m:
            continue
        _, value, size, sym_type, bind, _, ndx, name = m.groups()
        if ndx == "UND":
            continue
        name = VERSION_INDEX_RE.sub("", name or "").strip()
        symbols.append((f"0x{int(value, 16):08x}", parse_size(size),
                        sym_type, bind, name))
    return symbols


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument(
        "-i", "--input", type=Path,
        default=REPO_ROOT / "golden" / "abi_readelf_-Ws.txt",
        help="readelf -Ws text (default: golden/abi_readelf_-Ws.txt)",
    )
    ap.add_argument(
        "-o", "--output", type=Path,
        default=REPO_ROOT / "src" / "symbols.tsv",
        help="TSV output path (default: src/symbols.tsv)",
    )
    args = ap.parse_args(argv)

    try:
        text = args.input.read_text(encoding="utf-8", errors="replace")
    except OSError as exc:
        print(f"error: cannot read {args.input}: {exc}", file=sys.stderr)
        return 2

    symbols = parse_symbols(text)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", encoding="utf-8", newline="") as fh:
        fh.write("addr\tsize\ttype\tbind\tname\n")
        for row in symbols:
            fh.write("\t".join(str(field) for field in row) + "\n")

    counts = Counter(sym[2] for sym in symbols)
    print(f"defined symbols: {len(symbols)} -> {args.output}")
    print("counts by type:")
    for sym_type, count in sorted(counts.items(), key=lambda kv: (-kv[1], kv[0])):
        print(f"  {sym_type:<10} {count}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
