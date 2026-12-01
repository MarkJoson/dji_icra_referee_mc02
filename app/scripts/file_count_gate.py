#!/usr/bin/env python3
"""Count maintained project files and enforce the merged-tree structure."""
from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unit_source as us

ROOT = us.ROOT
COUNT_ROOTS = ("src", "include", "scripts", "docs")
EXCLUDE_PARTS = {"__pycache__", "ghidra", "golden", "build", "sdk", "rootfs", "rootfs_dump"}
EXCLUDE_SUFFIXES = (".tar.gz", ".core", ".pyc", ".o", ".elf", ".a", ".so")


def counted(path: Path) -> bool:
    if not path.is_file():
        return False
    rel = path.relative_to(ROOT)
    if any(part in EXCLUDE_PARTS for part in rel.parts):
        return False
    if any(path.name.endswith(s) for s in EXCLUDE_SUFFIXES):
        return False
    return True


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--max", type=int, default=200)
    args = ap.parse_args(argv)

    files: list[Path] = []
    for name in COUNT_ROOTS:
        base = ROOT / name
        if base.is_dir():
            files.extend(p for p in base.rglob("*") if counted(p))
    files.extend(p for p in ROOT.glob("*.md") if counted(p))
    files = sorted(set(files))

    by_dir: Counter = Counter()
    for p in files:
        rel = p.relative_to(ROOT)
        by_dir[rel.parts[0] if len(rel.parts) > 1 else "<root>"] += 1
    print(f"maintained files: {len(files)} (max {args.max})")
    for k in sorted(by_dir):
        print(f"  {k:12s} {by_dir[k]}")

    errors: list[str] = []

    def check(label: str, ok: bool, detail: str = "") -> None:
        if not ok:
            errors.append(label + (": " + detail if detail else ""))

    decomp_c = sorted((ROOT / "src" / "decomp").glob("*.c"))
    extra_c = sorted((ROOT / "src" / "decomp_extra").glob("*.c"))
    check("src/decomp has 25 clusters", len(decomp_c) == 25, str(len(decomp_c)))
    check(
        "src/decomp filenames are cluster_NN_*",
        all(re.fullmatch(r"cluster_[0-9]{2}_[A-Za-z0-9_]+\.c", p.name) for p in decomp_c),
        ",".join(p.name for p in decomp_c if not re.fullmatch(r"cluster_[0-9]{2}_[A-Za-z0-9_]+\.c", p.name))[:120],
    )
    check(
        "src/decomp has no original <addr>_*.c",
        not any(re.fullmatch(r"[0-9a-f]{8}_.+\.c", p.name) for p in decomp_c),
    )
    check("src/decomp_extra has exactly the extras cluster", len(extra_c) == 1 and extra_c[0].name == "cluster_extra_units.c",
          ",".join(p.name for p in extra_c))
    check("src/decomp2 is archived", not (ROOT / "src" / "decomp2").exists())
    check("src/decomp2_ghidra.tar.gz exists", (ROOT / "reference" / "decomp2_ghidra.tar.gz").is_file())
    for name in ("merge_units.tsv", "merge_clusters.tsv", "merge_overrides.tsv", "lab_alias_map.tsv"):
        check(f"src/{name} exists", (ROOT / "src" / name).is_file())

    try:
        rows = us.load_units()
        counts = Counter(r.kind for r in rows)
        check("manifest total 1130", len(rows) == 1130, str(len(rows)))
        check("manifest kinds", dict(counts) == {"decomp": 1024, "special": 3, "extra": 8, "extra_alias": 95}, str(dict(counts)))
        check("manifest decomp clusters 25", len({r.cluster for r in rows} - {"cluster_extra_units"}) == 25)
        lab = [l for l in (ROOT / "src" / "lab_alias_map.tsv").read_text(encoding="utf-8").splitlines()
               if l and not l.startswith("#")]
        check("lab_alias_map 95 rows", len(lab) == 95, str(len(lab)))
    except (OSError, ValueError) as exc:
        errors.append(f"manifest parse: {exc}")

    check("maintained file count under max", len(files) <= args.max, f"{len(files)} > {args.max}")

    if errors:
        print("FAIL")
        for e in errors:
            print("  " + e)
        return 1
    print("file count gate OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
