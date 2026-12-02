#!/usr/bin/env python3
"""Report residual meaningless identifiers in the compiled decomp tree."""
from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unit_source as us

ROOT = Path(__file__).resolve().parent.parent
PATTERNS = {
    "param": re.compile(r"\bparam_[0-9]+\b"),
    "ghidra_var": re.compile(r"\b(?:u|i|b|c|s|l|pu|pi|pb|pc|pv|ps|pp|pd|t)Var[0-9a-fA-F_]*\b"),
    "stack": re.compile(r"\b(?:au|u|i)?Stack_[A-Za-z0-9_]+\b"),
    "local": re.compile(r"\blocal_[A-Za-z0-9_]+\b"),
    "local_res": re.compile(r"\blocal_res[A-Za-z0-9_]*\b"),
    "in_stack": re.compile(r"\bin_[A-Za-z0-9_]+\b"),
    "extraout": re.compile(r"\bextraout_[A-Za-z0-9_]+\b"),
    "fun": re.compile(r"\bFUN_[0-9a-fA-F]{8}\b"),
    "dat": re.compile(r"\b(?:DAT|PTR|UNK|_DAT|s)_[A-Za-z0-9_]*\b"),
}


def strip_literals(text: str) -> str:
    out = list(text); i = 0; n = len(text); state = "code"
    while i < n:
        c = text[i]
        if state == "code":
            if c == '"': state = "string"; out[i] = " "
            elif c == "'": state = "char"; out[i] = " "
            elif c == "/" and i + 1 < n and text[i+1] == "/":
                state = "line"; out[i] = " "; out[i+1] = " "; i += 1
            elif c == "/" and i + 1 < n and text[i+1] == "*":
                state = "block"; out[i] = " "; out[i+1] = " "; i += 1
        elif state in ("string", "char"):
            q = '"' if state == "string" else "'"
            if c == "\\":
                out[i] = " "; i += 1
                if i < n: out[i] = " "
            elif c == q: state = "code"; out[i] = " "
            elif c != "\n": out[i] = " "
        elif state == "line":
            if c == "\n": state = "code"
            else: out[i] = " "
        elif state == "block":
            if c == "*" and i + 1 < n and text[i+1] == "/":
                out[i] = " "; out[i+1] = " "; i += 1; state = "code"
            elif c != "\n": out[i] = " "
        i += 1
    return "".join(out)


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--limit", type=int, default=40)
    args = ap.parse_args(argv)
    counts = Counter()
    per_file = Counter()
    samples = {}
    rows = us.load_units()
    idx = us.SourceIndex(rows)
    for row, text in idx.iter_texts():
        text = strip_literals(text)
        for name, pat in PATTERNS.items():
            for m in pat.finditer(text):
                counts[name] += 1
                per_file[row.source] += 1
                samples.setdefault(name, []).append((row.unit, m.group(0)))
    print("residual counts:")
    for name in PATTERNS:
        print(f"  {name:12s} {counts[name]}")
    print(f"total {sum(counts.values())} in {len(per_file)} files")
    print("top files:")
    for f, n in per_file.most_common(args.limit):
        print(f"  {n:5d} {f}")
    print("samples:")
    for name in PATTERNS:
        print(f"  {name}: {samples.get(name, [])[:5]}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
