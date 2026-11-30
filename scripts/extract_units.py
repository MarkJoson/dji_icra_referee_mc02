#!/usr/bin/env python3
"""Extract unit bodies from clustered containers into build/unit_src.

The extracted file keeps the original unit basename, so try_compile*.sh derives
the same -DOWN_<own> guard and object stem as before.
"""
from __future__ import annotations

import argparse
import hashlib
import shutil
import sys
from pathlib import Path
from typing import NoReturn

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unit_source as us

ROOT = us.ROOT


def die(msg: str) -> NoReturn:
    raise SystemExit(f"extract_units: {msg}")


def read_baseline(path: Path) -> dict[str, str]:
    out: dict[str, str] = {}
    with path.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            if len(p) >= 2:
                out[p[0]] = p[1]
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--outdir", type=Path, default=ROOT / "build" / "unit_src")
    ap.add_argument("--map", type=Path, default=us.MAP)
    ap.add_argument("--kind", action="append", default=[])
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--no-clean", action="store_true")
    ap.add_argument("--compare-originals", action="store_true")
    ap.add_argument("--baseline", type=Path)
    args = ap.parse_args(argv)

    if args.all:
        kinds = None
    else:
        if not args.kind:
            die("give --kind (repeatable) or --all")
        bad = set(args.kind) - us.KINDS
        if bad:
            die(f"unknown kinds: {sorted(bad)}")
        kinds = set(args.kind)

    rows = us.load_units(args.map)
    idx = us.SourceIndex(rows)
    outdir = args.outdir if args.outdir.is_absolute() else ROOT / args.outdir
    if not args.no_clean and outdir.exists():
        shutil.rmtree(outdir)
    outdir.mkdir(parents=True, exist_ok=True)

    base = read_baseline(args.baseline) if args.baseline else None
    written = 0
    compared = 0
    for row, body in idx.iter_units(kinds):
        out = outdir / (row.unit + ".c")
        out.write_bytes(body)
        written += 1
        if base is not None:
            digest = hashlib.sha256(body).hexdigest()
            if base.get(row.unit) != digest:
                die(f"baseline hash mismatch for {row.unit}")
            compared += 1
        if args.compare_originals:
            src = ROOT / row.source
            if not src.is_file():
                die(f"missing original {src}")
            if src.read_bytes() != body:
                die(f"byte mismatch for {row.unit}: {src}")
            compared += 1
    print(
        f"extracted {written} units to {outdir}"
        + (f", {compared} verified" if compared else "")
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
