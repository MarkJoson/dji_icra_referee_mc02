#!/usr/bin/env python3
"""Read and maintain the clustered decomp source containers.

A cluster file is a storage container, not a translation unit.  Each original
per-function source file is stored as an exact byte block:

    /* ===== UNIT BEGIN <unit> BYTES=<n> SHA256=<hex> ===== */
    <exactly n bytes>
    /* ===== UNIT END <unit> ===== */

The build extracts a block to build/unit_src/<unit>.c and compiles that file
with the original basename, so the existing compile scripts and object names
stay unchanged.
"""
from __future__ import annotations

import hashlib
import os
import re
import tempfile
from collections import OrderedDict
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MAP = ROOT / "src" / "merge_units.tsv"

BEGIN_RE = re.compile(
    rb"^/\* ===== UNIT BEGIN ([A-Za-z0-9_]+) BYTES=([0-9]+) "
    rb"SHA256=([0-9a-f]{64}) ===== \*/$"
)
UNIT_RE = re.compile(r"^[A-Za-z0-9_]+$")
KINDS = {"decomp", "special", "extra", "extra_alias"}


@dataclass(frozen=True)
class UnitRow:
    kind: str
    unit: str
    cluster: str
    order: int
    addr: str
    symbol: str
    object_stem: str
    source: str
    c_name: str


def body_sha(body: bytes) -> str:
    return hashlib.sha256(body).hexdigest()


def begin_line(unit: str, body: bytes) -> bytes:
    return (
        f"/* ===== UNIT BEGIN {unit} BYTES={len(body)} "
        f"SHA256={body_sha(body)} ===== */\n"
    ).encode("ascii")


def end_line(unit: str) -> bytes:
    return f"/* ===== UNIT END {unit} ===== */\n".encode("ascii")


def block_bytes(unit: str, body: bytes) -> bytes:
    return begin_line(unit, body) + body + b"\n" + end_line(unit)


def load_units(path: Path = MAP) -> list[UnitRow]:
    rows: list[UnitRow] = []
    seen: set[str] = set()
    with path.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            p += [""] * (9 - len(p))
            kind, unit, cluster, order, addr, symbol, object_stem, source, c_name = p[:9]
            if kind not in KINDS:
                raise ValueError(f"{path}: bad kind {kind!r} for {unit}")
            if not UNIT_RE.fullmatch(unit):
                raise ValueError(f"{path}: bad unit name {unit!r}")
            if not re.fullmatch(r"[0-9a-f]{8}", addr):
                raise ValueError(f"{path}: bad addr {addr!r} for {unit}")
            if unit in seen:
                raise ValueError(f"{path}: duplicate unit {unit}")
            seen.add(unit)
            rows.append(
                UnitRow(
                    kind=kind,
                    unit=unit,
                    cluster=cluster,
                    order=int(order or 0),
                    addr=addr,
                    symbol=symbol,
                    object_stem=object_stem,
                    source=source,
                    c_name=c_name,
                )
            )
    if not rows:
        raise ValueError(f"{path}: no units")
    return rows


def _cluster_path_from_rows(cluster: str, rows: list[UnitRow]) -> Path:
    for row in rows:
        if row.cluster != cluster:
            continue
        d = (ROOT / Path(row.source).parent).resolve()
        cands = sorted(d.glob(f"cluster_*_{cluster}.c"))
        if len(cands) == 1:
            return cands[0]
        if len(cands) > 1:
            raise ValueError(f"multiple container files for {cluster}: {cands}")
        exact = d / (cluster + ".c")
        if exact.is_file():
            return exact
        raise FileNotFoundError(f"no container file for {cluster} in {d}")
    raise KeyError(f"cluster not in map: {cluster}")


def parse_cluster(path: Path, strict: bool = True) -> "OrderedDict[str, bytes]":
    data = path.read_bytes()
    units: "OrderedDict[str, bytes]" = OrderedDict()
    pos = 0
    n = len(data)
    while pos < n:
        line_end = data.find(b"\n", pos)
        if line_end < 0:
            line_end = n
        line = data[pos:line_end]
        m = BEGIN_RE.match(line)
        if not m:
            stripped = line.lstrip()
            if strict and stripped and not (
                stripped.startswith(b"/*")
                or stripped.startswith(b"*")
                or stripped.startswith(b"//")
            ):
                raise ValueError(f"{path}: unexpected text outside a UNIT block at byte {pos}")
            pos = line_end + 1
            continue
        unit = m.group(1).decode("ascii")
        nbytes = int(m.group(2))
        sha = m.group(3).decode("ascii")
        body_start = line_end + 1
        body_end = body_start + nbytes
        if body_end > n:
            raise ValueError(f"{path}: truncated body for {unit}")
        body = data[body_start:body_end]
        if body_sha(body) != sha:
            raise ValueError(f"{path}: SHA-256 mismatch for {unit}")
        if body_end >= n or data[body_end:body_end + 1] != b"\n":
            raise ValueError(f"{path}: missing separator newline for {unit}")
        end_start = body_end + 1
        end_line_end = data.find(b"\n", end_start)
        if end_line_end < 0:
            end_line_end = n
        want_end = f"/* ===== UNIT END {unit} ===== */".encode("ascii")
        if data[end_start:end_line_end] != want_end:
            raise ValueError(f"{path}: bad END marker for {unit}")
        if unit in units:
            raise ValueError(f"{path}: duplicate unit {unit}")
        units[unit] = body
        pos = end_line_end + 1
    if not units:
        raise ValueError(f"{path}: no units")
    return units


class SourceIndex:
    """Resolve units to their container bodies with per-file caching."""

    def __init__(self, rows: list[UnitRow] | None = None):
        self.rows = rows if rows is not None else load_units()
        self.by_unit = {r.unit: r for r in self.rows}
        self._cluster_cache: dict[Path, "OrderedDict[str, bytes]"] = {}
        self._cluster_paths: dict[str, Path] = {}
        for row in self.rows:
            self._cluster_paths.setdefault(
                row.cluster, _cluster_path_from_rows(row.cluster, self.rows)
            )

    def cluster_path(self, cluster: str) -> Path:
        return self._cluster_paths[cluster]

    def cluster_units(self, cluster: str) -> "OrderedDict[str, bytes]":
        path = self.cluster_path(cluster)
        if path not in self._cluster_cache:
            self._cluster_cache[path] = parse_cluster(path)
        return self._cluster_cache[path]

    def body(self, unit: str) -> bytes:
        row = self.by_unit[unit]
        units = self.cluster_units(row.cluster)
        if unit not in units:
            raise KeyError(f"{unit}: not found in {self.cluster_path(row.cluster)}")
        return units[unit]

    def row(self, unit: str) -> UnitRow:
        return self.by_unit[unit]

    def iter_units(self, kinds: set[str] | None = None):
        for row in self.rows:
            if kinds is not None and row.kind not in kinds:
                continue
            yield row, self.body(row.unit)

    def iter_texts(self, kinds: set[str] | None = None):
        for row, body in self.iter_units(kinds):
            yield row, body.decode("utf-8", errors="replace")

    def text_for(self, source_path: str | Path) -> str:
        unit = Path(source_path).stem
        return self.body(unit).decode("utf-8", errors="replace")

    def extract_unit(self, unit: str, outpath: Path) -> None:
        outpath.write_bytes(self.body(unit))

    def replace_unit(self, unit: str, new_body: bytes) -> None:
        row = self.by_unit[unit]
        path = self.cluster_path(row.cluster)
        old = path.read_bytes()
        first = old.find(b"/* ===== UNIT BEGIN ")
        if first < 0 or (first > 0 and old[first - 1] != 10):
            raise ValueError(f"{path}: cannot locate first BEGIN marker")
        header = old[:first]
        units = parse_cluster(path)
        if unit not in units:
            raise KeyError(f"{unit}: not found in {path}")
        units[unit] = new_body
        out = bytearray(header)
        for u, body in units.items():
            out += block_bytes(u, body)
        fd, tmp = tempfile.mkstemp(prefix=path.name + ".", dir=str(path.parent))
        try:
            with os.fdopen(fd, "wb") as fh:
                fh.write(out)
            os.replace(tmp, path)
        finally:
            try:
                os.unlink(tmp)
            except OSError:
                pass
        self._cluster_cache.pop(path, None)


def main(argv: list[str] | None = None) -> int:
    import argparse

    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--map", type=Path, default=MAP)
    ap.add_argument("--check", action="store_true", help="parse every cluster and report counts")
    args = ap.parse_args(argv)
    rows = load_units(args.map)
    idx = SourceIndex(rows)
    counts: dict[str, int] = {}
    total = 0
    for row, body in idx.iter_units():
        counts[row.kind] = counts.get(row.kind, 0) + 1
        total += len(body)
    print("units", len(rows), "bytes", total, "kinds", counts)
    if args.check:
        for cluster in sorted({r.cluster for r in rows}):
            units = idx.cluster_units(cluster)
            mapped = {r.unit for r in rows if r.cluster == cluster}
            if set(units) != mapped:
                raise SystemExit(
                    f"{cluster}: cluster/map mismatch "
                    f"extra={sorted(set(units)-mapped)[:5]} missing={sorted(mapped-set(units))[:5]}"
                )
        print("check OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
