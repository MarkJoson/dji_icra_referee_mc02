#!/usr/bin/env python3
"""Convert Wave 2 per-agent edit TSVs into the main rename-map schema.

Wave 2 edit TSV header:
  kind scope old_name new_name file confidence rationale
Output: build/rename_batches/wave2_edits_map.tsv (10-column map schema)
"""
from __future__ import annotations

import argparse
import glob
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT.parent / "build" / "app"
HDR = ["kind", "scope", "old_name", "new_name", "old_addr", "file",
       "occurrences", "confidence", "status", "rationale"]
C_KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if inline int long register restrict return short signed sizeof static struct switch
typedef union unsigned void volatile while _Bool _Complex _Imaginary""".split())


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--edits", default=str(BUILD / "rename_proposals" / "wave2_A*_edits.tsv"))
    ap.add_argument("--out", type=Path, default=BUILD / "rename_batches" / "wave2_edits_map.tsv")
    ap.add_argument("--report", type=Path, default=BUILD / "rename_batches" / "wave2_edits_report.txt")
    args = ap.parse_args(argv)

    files = sorted(Path(p) for p in glob.glob(str(ROOT / args.edits)))
    rows = []
    for f in files:
        with f.open(encoding="utf-8", errors="replace") as fh:
            fh.readline()
            for line in fh:
                line = line.rstrip("\n")
                if not line or line.startswith("#"):
                    continue
                p = line.split("\t")
                p += [""] * (7 - len(p))
                kind, scope, old, new, file, conf, why = p[:7]
                rows.append([kind, scope, old, new, "", file, "", conf, "ACTIVE", why])
    # Deduplicate/validate.
    errors = []
    seen = {}
    for r in rows:
        kind, scope, old, new, _, file, _, conf, _, _ = r
        if kind not in ("local", "param", "static", "const"):
            errors.append(f"{file}:{old}: unsupported kind {kind}")
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", new or "") or new in C_KEYWORDS:
            errors.append(f"{file}:{old}: invalid new name {new!r}")
        key = (kind, file, scope, new)
        if key in seen:
            errors.append(f"{file}:{scope}: duplicate new name {new} (also {seen[key]})")
        seen[key] = old
    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("w", encoding="utf-8") as fh:
        fh.write("\t".join(HDR) + "\n")
        for r in rows:
            fh.write("\t".join(r) + "\n")
    with args.report.open("w", encoding="utf-8") as fh:
        fh.write(f"edit files: {len(files)}\n")
        fh.write(f"entries: {len(rows)}\n")
        for kind in ("local", "param", "static", "const"):
            fh.write(f"{kind}: {sum(1 for r in rows if r[0]==kind)}\n")
        fh.write("errors:\n")
        for e in errors:
            fh.write("  " + e + "\n")
    print(f"entries={len(rows)} errors={len(errors)} -> {args.out}")
    for e in errors[:20]:
        print("  " + e)
    return 0 if not errors else 1


if __name__ == "__main__":
    sys.exit(main())
