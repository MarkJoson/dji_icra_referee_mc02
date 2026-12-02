#!/usr/bin/env python3
"""Merge Wave 1 proposal TSVs into a batch map and report conflicts.

Proposal TSV header:
  kind scope old_name new_name old_addr file occurrences confidence status rationale

Outputs:
  build/rename_batches/wave1_map.tsv
  build/rename_batches/wave1_merge_report.txt
"""
from __future__ import annotations

import argparse
import glob
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT.parent / "build" / "app"
C_KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if inline int long register restrict return short signed sizeof static struct switch
typedef union unsigned void volatile while _Bool _Complex _Imaginary""".split())
HDR = ["kind", "scope", "old_name", "new_name", "old_addr", "file",
       "occurrences", "confidence", "status", "rationale"]


def load_rows(path: Path):
    out = []
    with path.open(encoding="utf-8", errors="replace") as fh:
        fh.readline()
        # Accept exact header or a superset with asm_name.
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            if len(p) < len(HDR):
                p += [""] * (len(HDR) - len(p))
            out.append(p[:len(HDR)])
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--proposals", default=str(BUILD / "rename_proposals" / "*.tsv"))
    ap.add_argument("--out", type=Path, default=BUILD / "rename_batches" / "wave1_map.tsv")
    ap.add_argument("--report", type=Path, default=BUILD / "rename_batches" / "wave1_merge_report.txt")
    args = ap.parse_args(argv)

    files = sorted(Path(p) for p in glob.glob(str(ROOT / args.proposals)))
    if not files:
        print("no proposal files found", file=sys.stderr)
        return 2
    rows = []
    for f in files:
        for r in load_rows(f):
            r.append(str(f.relative_to(ROOT)))
            rows.append(r)
    # Constants are file-local/context-dependent: keep them separate, keyed by file+literal.
    const_rows = [r for r in rows if r[0] == "const"]
    const_seen: dict[tuple[str, str, str], list[str]] = {}
    for r in const_rows:
        const_seen.setdefault((r[5], r[2], r[3]), r)
    const_path = BUILD / "rename_batches" / "wave1_constants.tsv"

    # Deduplicate identical old->new proposals; report conflicts (functions/globals/locals).
    by_old: dict[str, list[list[str]]] = defaultdict(list)
    for r in rows:
        if r[0] != "const":
            by_old[r[2]].append(r)
    chosen: dict[str, list[str]] = {}
    conflicts = []
    for old, rs in by_old.items():
        news = {r[3] for r in rs}
        if len(news) > 1:
            conflicts.append(f"{old}: conflicting proposals {sorted(news)}")
        # Prefer ACTIVE and highest confidence.
        rs.sort(key=lambda r: (r[8].upper() != "ACTIVE", -float(r[7] or 0)))
        chosen[old] = rs[0]

    ban = set()
    bp = BUILD / "rename_baseline" / "banlist.txt"
    if bp.is_file():
        ban = {l.strip() for l in bp.read_text(encoding="utf-8").splitlines() if l.strip()}
    old_names = set(chosen)
    allowed_ban = ban - old_names
    errors = []
    seen_new: dict[str, str] = {}
    for old, r in chosen.items():
        kind, scope, _, new, _addr, file = r[:6]
        status = r[8]
        if status.upper() == "DO_NOT_RENAME":
            continue
        if kind not in ("func", "global", "local", "param", "const", "static"):
            errors.append(f"{old}: unsupported kind {kind}")
        if new in C_KEYWORDS or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", new):
            errors.append(f"{old}: invalid new name {new!r}")
        if new in allowed_ban:
            errors.append(f"{old}: new name in banlist: {new}")
        key = f"{kind}:{new}" if kind in ("func", "global") else f"{kind}:{file}:{scope}:{new}"
        if key in seen_new:
            errors.append(f"{old}: duplicate new name {new} (also {seen_new[key]})")
        seen_new[key] = old
        if kind == "func" and not old.startswith("FUN_"):
            errors.append(f"{old}: func must target FUN_")
        if kind == "global" and not re.match(r"^(DAT|PTR|UNK|_DAT|s)_", old):
            errors.append(f"{old}: global must target DAT_/PTR_/UNK_/_DAT/s_")
        if kind == "func" and file:
            fp = ROOT / file
            if not fp.is_file():
                errors.append(f"{old}: source file missing {file}")

    args.out.parent.mkdir(parents=True, exist_ok=True)
    with args.out.open("w", encoding="utf-8") as fh:
        fh.write("\t".join(HDR) + "\n")
        for old in sorted(chosen, key=lambda x: (chosen[x][0], x)):
            r = chosen[old]
            fh.write("\t".join(r[:len(HDR)]) + "\n")
    with const_path.open("w", encoding="utf-8") as fh:
        fh.write("\t".join(HDR) + "\n")
        for key in sorted(const_seen):
            fh.write("\t".join(const_seen[key][:len(HDR)]) + "\n")
    with args.report.open("w", encoding="utf-8") as fh:
        fh.write(f"proposal files: {len(files)}\n")
        fh.write(f"old names: {len(chosen)}\n")
        for kind in ("func", "global", "local", "param", "const", "static"):
            if kind == "const":
                fh.write(f"const: {len(const_seen)}\n")
            else:
                fh.write(f"{kind}: {sum(1 for r in chosen.values() if r[0]==kind)}\n")
        fh.write("conflicts:\n")
        for c in conflicts:
            fh.write("  " + c + "\n")
        fh.write("errors:\n")
        for e in errors:
            fh.write("  " + e + "\n")
        fh.write("low-confidence (<0.6):\n")
        for old, r in chosen.items():
            try: c = float(r[7] or 0)
            except ValueError: c = 0
            if c < 0.6 and r[8].upper() != "DO_NOT_RENAME":
                fh.write(f"  {old}\t{r[3]}\t{c}\t{r[9]}\n")
    print(f"merged {len(chosen)} names -> {args.out}")
    print(f"conflicts={len(conflicts)} errors={len(errors)}")
    for e in errors[:20]:
        print("  " + e)
    return 0 if not errors else 1


if __name__ == "__main__":
    sys.exit(main())
