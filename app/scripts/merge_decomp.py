#!/usr/bin/env python3
"""Generate the clustered decomp source containers and their manifests.

The cluster files are storage containers, never translation units.  Each
original per-function file is stored byte-exactly and extracted by
extract_units.py before compilation, so object files and link order are
unchanged.

Usage:
  merge_decomp.py --write [--force]
  merge_decomp.py --check [--against-originals]
  merge_decomp.py --capture-baseline
"""
from __future__ import annotations

import argparse
import hashlib
import re
import sys
from collections import Counter
from pathlib import Path
from typing import NoReturn

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unit_source as us

ROOT = us.ROOT
BUILD = ROOT.parent / "build" / "app"
DECOMP = ROOT / "src" / "decomp"
EXTRA = ROOT / "src" / "decomp_extra"
MAP = ROOT / "src" / "merge_units.tsv"
LAB_MAP = ROOT / "src" / "lab_alias_map.tsv"
RULES = ROOT / "src" / "merge_clusters.tsv"
OVERRIDES = ROOT / "src" / "merge_overrides.tsv"
RENAME_MAP = ROOT / "src" / "rename_map.tsv"
REPORT = BUILD / "merge_report.tsv"
BASELINE = BUILD / "merge_baseline"

SPECIAL = {"00411734__init", "00412000___start", "00446140__fini"}
SPECIAL_CLUSTER = "boot_main"
EXPECTED_COUNTS = {"decomp": 1022, "special": 3, "extra": 8, "extra_alias": 95}
EXPECTED_TOTAL = sum(EXPECTED_COUNTS.values())
UNIT_RE = re.compile(r"^([0-9a-f]{8})_(.+)$")
LAB_RE = re.compile(r"^LAB_([0-9a-f]{8})$")


def die(msg: str) -> NoReturn:
    raise SystemExit(f"merge_decomp: {msg}")


def read_func_names() -> dict[str, str]:
    names: dict[str, str] = {}
    if not RENAME_MAP.is_file():
        die(f"missing {RENAME_MAP}")
    with RENAME_MAP.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            p += [""] * (10 - len(p))
            if p[0] != "func" or p[8].upper() == "DO_NOT_RENAME":
                continue
            unit = Path(p[5]).stem
            names[unit] = p[3]
    return names


def read_rules() -> tuple[list[tuple[int, str, re.Pattern[str]]], list[tuple[int, str, int, int]]]:
    if not RULES.is_file():
        die(f"missing {RULES}")
    prefix: list[tuple[int, str, re.Pattern[str]]] = []
    fallback: list[tuple[int, str, int, int]] = []
    seen: set[int] = set()
    with RULES.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            p += [""] * (5 - len(p))
            order = int(p[0])
            cluster = p[1]
            pattern = p[2].strip()
            if order in seen:
                die(f"duplicate rule order {order}")
            seen.add(order)
            if pattern:
                prefix.append((order, cluster, re.compile(pattern)))
            else:
                vals = [x for x in p[2:] if x]
                if len(vals) < 2:
                    die(f"fallback row {order} ({cluster}) lacks address range")
                fallback.append((order, cluster, int(vals[-2], 16), int(vals[-1], 16)))
    prefix.sort(key=lambda x: x[0])
    fallback.sort(key=lambda x: x[0])
    if not prefix or not fallback:
        die("merge_clusters.tsv must contain prefix and fallback rows")
    return prefix, fallback


def read_overrides() -> dict[str, str]:
    out: dict[str, str] = {}
    if not OVERRIDES.is_file():
        return out
    with OVERRIDES.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            if len(p) < 2:
                die(f"bad override row: {line!r}")
            out[p[0]] = p[1]
    return out


def check_body(path: Path, body: bytes) -> None:
    if not body:
        die(f"{path}: empty unit")
    if b"\r" in body or b"\x00" in body:
        die(f"{path}: contains CR or NUL")
    for line in body.splitlines():
        if line.startswith(b"/* ===== UNIT BEGIN ") or line.startswith(b"/* ===== UNIT END "):
            die(f"{path}: contains a marker-like line")


def cluster_for(
    unit: str,
    addr: int,
    c_name: str,
    overrides: dict[str, str],
    prefix: list[tuple[int, str, re.Pattern[str]]],
    fallback: list[tuple[int, str, int, int]],
    special: bool,
) -> str:
    if special:
        return SPECIAL_CLUSTER
    if unit in overrides:
        return overrides[unit]
    for _order, cluster, pat in prefix:
        if pat.search(c_name):
            return cluster
    for _order, cluster, lo, hi in fallback:
        if lo <= addr <= hi:
            return cluster
    die(f"no cluster rule for {unit} (addr 0x{addr:08x}, c_name {c_name!r})")


def collect() -> tuple[list[dict], list[dict], list[dict]]:
    func_names = read_func_names()
    prefix, fallback = read_rules()
    overrides = read_overrides()
    clusters_seen = {c for _, c, _ in prefix} | {c for _, c, _, _ in fallback}
    for unit, cluster in overrides.items():
        if cluster not in clusters_seen:
            die(f"override {unit}: unknown cluster {cluster}")

    dec: list[dict] = []
    for p in sorted(DECOMP.glob("*.c")):
        if p.name.startswith("cluster_"):
            continue
        unit = p.stem
        m = UNIT_RE.match(unit)
        if not m:
            die(f"bad decomp filename {p.name}")
        addr = int(m.group(1), 16)
        suffix = m.group(2)
        special = unit in SPECIAL
        c_name = func_names.get(unit, suffix)
        cluster = cluster_for(unit, addr, c_name, overrides, prefix, fallback, special)
        dec.append(
            {
                "kind": "special" if special else "decomp",
                "unit": unit,
                "cluster": cluster,
                "order": 0,
                "addr": m.group(1),
                "symbol": suffix,
                "object_stem": "" if special else unit,
                "source": str(p.relative_to(ROOT)),
                "c_name": c_name,
                "path": p,
                "body": p.read_bytes(),
            }
        )
    dec.sort(key=lambda r: int(r["addr"], 16))

    ext: list[dict] = []
    lab_rows: list[dict] = []
    for p in sorted(EXTRA.glob("*.c")):
        if p.name.startswith("cluster_"):
            continue
        unit = p.stem
        m = LAB_RE.match(unit)
        if not m:
            die(f"bad extras filename {p.name}")
        addr = m.group(1)
        targets = sorted(DECOMP.glob(f"{addr}_*.c"))
        if targets:
            target = targets[0].stem
            target_symbol = target.split("_", 1)[1]
            kind = "extra_alias"
            symbol = ""
            object_stem = ""
            c_name = ""
            lab_rows.append(
                {"addr": addr, "target_object": target, "target_symbol": target_symbol}
            )
        else:
            kind = "extra"
            symbol = f"FUN_{addr}"
            object_stem = f"extra_LAB_{addr}"
            c_name = symbol
        ext.append(
            {
                "kind": kind,
                "unit": unit,
                "cluster": "cluster_extra_units",
                "order": 0,
                "addr": addr,
                "symbol": symbol,
                "object_stem": object_stem,
                "source": str(p.relative_to(ROOT)),
                "c_name": c_name,
                "path": p,
                "body": p.read_bytes(),
            }
        )
    ext.sort(key=lambda r: r["unit"])
    lab_rows.sort(key=lambda r: int(r["addr"], 16))
    return dec, ext, lab_rows


def write_clusters(dec: list[dict], ext: list[dict], prefix, fallback) -> None:
    order = {c: o for o, c, _ in prefix}
    order.update({c: o for o, c, _, _ in fallback})
    order["cluster_extra_units"] = 10**6
    by_cluster: dict[str, list[dict]] = {}
    for row in dec + ext:
        by_cluster.setdefault(row["cluster"], []).append(row)
    for cluster, rows in by_cluster.items():
        rows.sort(key=lambda r: (int(r["addr"], 16), r["unit"]))
    for cluster in sorted(by_cluster, key=lambda c: order[c]):
        rows = by_cluster[cluster]
        if not rows:
            die(f"empty cluster {cluster}")
        out_dir = EXTRA if cluster == "cluster_extra_units" else DECOMP
        if cluster == "cluster_extra_units":
            path = out_dir / "cluster_extra_units.c"
            title = "extra_units"
        else:
            path = out_dir / f"cluster_{order[cluster]:02d}_{cluster}.c"
            title = cluster
        header = (
            f"/* Cluster: {title}\n"
            " * STORAGE CONTAINER ONLY - never compiled as a translation unit.\n"
            " * Build extracts each UNIT block to build/unit_src/<unit>.c.\n"
            " * See src/merge_units.tsv and docs/CLUSTERS.md.\n"
            " */\n"
        ).encode("ascii")
        out = bytearray(header)
        for row in rows:
            body = row["body"]
            check_body(row["path"], body)
            out += us.block_bytes(row["unit"], body)
        path.write_bytes(out)


def write_manifests(dec: list[dict], ext: list[dict], lab_rows: list[dict]) -> None:
    seq = 1
    all_rows: list[dict] = []
    for row in dec + ext:
        row["order"] = seq
        seq += 1
        all_rows.append(row)
    lines = [
        "# kind\tunit\tcluster\torder\taddr\tsymbol\tobject_stem\tsource\tc_name",
    ]
    for row in all_rows:
        fields = [
            row["kind"],
            row["unit"],
            row["cluster"],
            str(row["order"]),
            row["addr"],
            row["symbol"],
            row["object_stem"],
            row["source"],
            row["c_name"],
        ]
        if any("\t" in f or "\n" in f for f in fields):
            die(f"bad field in {row['unit']}")
        lines.append("\t".join(fields))
    MAP.write_text("\n".join(lines) + "\n", encoding="utf-8")

    lab_lines = ["# lab_addr\ttarget_object_stem\ttarget_symbol"]
    for row in lab_rows:
        lab_lines.append(
            f"{row['addr']}\t{row['target_object']}\t{row['target_symbol']}"
        )
    LAB_MAP.write_text("\n".join(lab_lines) + "\n", encoding="utf-8")

    counts = Counter(r["kind"] for r in all_rows)
    by_cluster: dict[str, Counter] = {}
    for row in all_rows:
        by_cluster.setdefault(row["cluster"], Counter())[row["kind"]] += 1
    rep = ["# cluster\tcount\tkinds"]
    for cluster in sorted(by_cluster, key=lambda c: min(r["order"] for r in all_rows if r["cluster"] == c)):
        c = by_cluster[cluster]
        rep.append(f"{cluster}\t{sum(c.values())}\t" + ",".join(f"{k}={c[k]}" for k in sorted(c)))
    REPORT.parent.mkdir(parents=True, exist_ok=True)
    REPORT.write_text("\n".join(rep) + "\n", encoding="utf-8")
    print("counts", dict(counts), "clusters", len(by_cluster), "lab_aliases", len(lab_rows))


def cmd_write(force: bool) -> None:
    originals = [p for p in DECOMP.glob("*.c") if not p.name.startswith("cluster_")] + [
        p for p in EXTRA.glob("*.c") if not p.name.startswith("cluster_")
    ]
    if not originals:
        die("no originals found; cannot regenerate containers (restore build/merge_backup first)")
    existing = [p for p in DECOMP.glob("cluster_*.c")] + [p for p in EXTRA.glob("cluster_*.c")]
    if existing and not force:
        die(f"{len(existing)} cluster files already exist; use --force to overwrite")
    if force:
        for p in existing:
            p.unlink()
    dec, ext, lab_rows = collect()
    counts = Counter(r["kind"] for r in dec + ext)
    if counts["decomp"] != EXPECTED_COUNTS["decomp"]:
        die(f"decomp count {counts['decomp']} != {EXPECTED_COUNTS['decomp']}")
    if counts["special"] != EXPECTED_COUNTS["special"]:
        die(f"special count {counts['special']} != {EXPECTED_COUNTS['special']}")
    if counts["extra"] != EXPECTED_COUNTS["extra"]:
        die(f"extra count {counts['extra']} != {EXPECTED_COUNTS['extra']}")
    if counts["extra_alias"] != EXPECTED_COUNTS["extra_alias"]:
        die(f"extra_alias count {counts['extra_alias']} != {EXPECTED_COUNTS['extra_alias']}")
    write_clusters(dec, ext, *read_rules())
    write_manifests(dec, ext, lab_rows)
    print(f"wrote {len(dec)} decomp/special + {len(ext)} extra units")


def cmd_check(against_originals: bool, map_path: Path) -> None:
    rows = us.load_units(map_path)
    counts = Counter(r.kind for r in rows)
    if dict(counts) != EXPECTED_COUNTS:
        die(f"kind counts {dict(counts)} != {EXPECTED_COUNTS}")
    idx = us.SourceIndex(rows)
    for cluster in sorted({r.cluster for r in rows}):
        units = idx.cluster_units(cluster)
        mapped = {r.unit for r in rows if r.cluster == cluster}
        if set(units) != mapped:
            die(
                f"{cluster}: cluster/map mismatch "
                f"extra={sorted(set(units) - mapped)[:5]} "
                f"missing={sorted(mapped - set(units))[:5]}"
            )
    # specials must be in boot cluster
    for r in rows:
        if r.kind == "special" and r.cluster != SPECIAL_CLUSTER:
            die(f"special {r.unit} in {r.cluster}, expected {SPECIAL_CLUSTER}")
    # object stems unique
    objs = [r.object_stem for r in rows if r.object_stem]
    if len(objs) != len(set(objs)):
        die("duplicate object stems")
    # lab map
    lab = [l for l in LAB_MAP.read_text(encoding="utf-8").splitlines() if l and not l.startswith("#")]
    if len(lab) != EXPECTED_COUNTS["extra_alias"]:
        die(f"lab_alias_map rows {len(lab)} != {EXPECTED_COUNTS['extra_alias']}")
    # cluster files
    decomp_files = sorted(p.name for p in DECOMP.glob("*.c"))
    if any(re.match(r"^[0-9a-f]{8}_", n) for n in decomp_files):
        print("note: original decomp sources still present (A/B phase)")
    clusters = {r.cluster for r in rows}
    decomp_clusters = clusters - {"cluster_extra_units"}
    if len(decomp_clusters) != 25:
        die(f"expected 25 decomp clusters, found {len(decomp_clusters)}: {sorted(decomp_clusters)}")
    if "cluster_extra_units" not in clusters:
        die("missing cluster_extra_units")
    if against_originals:
        originals = {p.stem for p in DECOMP.glob("*.c") if not p.name.startswith("cluster_")}
        expected = {r.unit for r in rows if r.source.startswith("src/decomp/")}
        if originals != expected:
            die(f"decomp originals mismatch missing={sorted(expected-originals)[:5]}")
        extras = {p.stem for p in EXTRA.glob("*.c") if not p.name.startswith("cluster_")}
        expected_extra = {r.unit for r in rows if r.source.startswith("src/decomp_extra/")}
        if extras != expected_extra:
            die(f"extras originals mismatch missing={sorted(expected_extra-extras)[:5]}")
        for r in rows:
            body = idx.body(r.unit)
            path = ROOT / r.source
            if not path.is_file():
                die(f"missing original {path}")
            if path.read_bytes() != body:
                die(f"byte mismatch {r.unit}: {path}")
    print(f"check OK: {len(rows)} units, kinds {dict(counts)}, clusters {len({r.cluster for r in rows})}")


def cmd_capture_baseline() -> None:
    BASELINE.mkdir(parents=True, exist_ok=True)
    rows: list[tuple[str, str, str]] = []
    for p in sorted(list(DECOMP.glob("*.c")) + list(EXTRA.glob("*.c"))):
        if p.name.startswith("cluster_"):
            continue
        rows.append((p.stem, hashlib.sha256(p.read_bytes()).hexdigest(), str(p.relative_to(ROOT))))
    with (BASELINE / "source_hashes.tsv").open("w", encoding="utf-8") as fh:
        fh.write("# unit\tsha256\tsource\n")
        for unit, digest, src in rows:
            fh.write(f"{unit}\t{digest}\t{src}\n")
    print("baseline source hashes", len(rows))


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--force", action="store_true")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--against-originals", action="store_true")
    ap.add_argument("--capture-baseline", action="store_true")
    ap.add_argument("--map", type=Path, default=MAP)
    args = ap.parse_args(argv)
    if args.write:
        cmd_write(args.force)
    if args.check:
        cmd_check(args.against_originals, args.map)
    if args.capture_baseline:
        cmd_capture_baseline()
    if not (args.write or args.check or args.capture_baseline):
        ap.error("choose --write, --check, or --capture-baseline")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
