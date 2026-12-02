#!/usr/bin/env python3
"""Validate a rename batch against the captured baseline.

Checks:
  * every map entry was applied (new names present, old code tokens absent);
  * function asm aliases and prototype guards are consistent;
  * global macro RHS values are unchanged from the baseline headers;
  * every compiled source file suffix resolves to a defined FUNC symbol;
  * golden defined names are still defined and the UND dynsym set is unchanged;
  * linked .dynstr/section layout matches the baseline;
  * object-level .text/.rodata/.data section hashes match the baseline;
  * build/objs has no stale objects.

Exit status is 0 only when every check passes.
"""
from __future__ import annotations

import argparse
import os
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import unit_source as us

ROOT = Path(__file__).resolve().parent.parent
BUILD = ROOT.parent / "build" / "app"
DECOMP = ROOT / "src" / "decomp"
EXTRA = ROOT / "src" / "decomp_extra"
INCLUDE = ROOT / "include"
PROTOS = INCLUDE / "ghidra_protos.h"
GLOBALS = INCLUDE / "ghidra_globals.h"
GLOBALS_REL = INCLUDE / "ghidra_globals_rel.h"
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
SPECIAL = {"00411734__init.c", "00412000___start.c", "00446140__fini.c"}


def strip_literals(text: str) -> str:
    out = list(text)
    i, n = 0, len(text)
    state = "code"
    while i < n:
        c = text[i]
        if state == "code":
            if c == '"':
                state = "string"; out[i] = " "
            elif c == "'":
                state = "char"; out[i] = " "
            elif c == "/" and i + 1 < n and text[i+1] == "/":
                state = "line"; out[i] = " "; out[i+1] = " "; i += 1
            elif c == "/" and i + 1 < n and text[i+1] == "*":
                state = "block"; out[i] = " "; out[i+1] = " "; i += 1
        elif state in ("string", "char"):
            quote = '"' if state == "string" else "'"
            if c == "\\":
                out[i] = " "; i += 1
                if i < n: out[i] = " "
            elif c == quote:
                state = "code"; out[i] = " "
            elif c != "\n":
                out[i] = " "
        elif state == "line":
            if c == "\n": state = "code"
            else: out[i] = " "
        elif state == "block":
            if c == "*" and i + 1 < n and text[i+1] == "/":
                out[i] = " "; out[i+1] = " "; i += 1; state = "code"
            elif c != "\n": out[i] = " "
        i += 1
    return "".join(out)


def read_map(path: Path):
    rows = []
    with path.open(encoding="utf-8") as fh:
        fh.readline()
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            p += [""] * (10 - len(p))
            if p[8].upper() == "DO_NOT_RENAME":
                continue
            rows.append(p[:10])
    return rows


def parse_readelf_sections(text: str) -> dict[str, tuple[int, int, int]]:
    secs = {}
    for line in text.splitlines():
        m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+\S+\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)\s+([0-9a-fA-F]+)", line)
        if m:
            secs[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16))
    return secs


def parse_symbols(text: str):
    defined: set[str] = set()
    funcs: set[str] = set()
    und: set[str] = set()
    for line in text.splitlines():
        p = line.split()
        if len(p) < 8:
            continue
        name = p[7]
        ndx = p[6]
        if p[3] == "FILE":
            continue
        if ndx == "UND":
            und.add(name)
        else:
            defined.add(name)
            if p[3] == "FUNC":
                funcs.add(name)
    return defined, funcs, und


def clean_symset(names: set[str]) -> set[str]:
    # Drop FILE symbols and compiler-suffixed local statics (e.g. fdshown.5242);
    # only the golden/global symbol set is part of the ABI invariant.
    return {n for n in names
            if not re.fullmatch(r"(tmp\..*|.*)\.(c|S|o)", n)
            and not re.fullmatch(r".*\.\d+", n)}


def object_hashes(objdir: Path) -> dict[tuple[str, str], tuple[int, str]]:
    out: dict[tuple[str, str], tuple[int, str]] = {}
    objcopy = "llvm-objcopy-18"
    for obj in sorted(objdir.glob("*.o")):
        base = obj.stem
        for sec in ("text", "rodata", "data"):
            tmp = Path("/tmp") / f"rc_{os.getpid()}_{base}_{sec}"
            try:
                subprocess.run([objcopy, "-O", "binary", f"--only-section=.{sec}", str(obj), str(tmp)],
                               check=False, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
                if not tmp.exists():
                    tmp.write_bytes(b"")
                data = tmp.read_bytes()
                import hashlib
                out[(base, sec)] = (len(data), hashlib.sha256(data).hexdigest())
            finally:
                try: tmp.unlink()
                except OSError: pass
    return out


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--map", type=Path, default=ROOT / "src" / "rename_map.tsv")
    ap.add_argument("--elf", type=Path, default=BUILD / "wifiapp_rel.elf")
    ap.add_argument("--baseline", type=Path, default=BUILD / "rename_baseline")
    ap.add_argument("--skip-objects", action="store_true")
    args = ap.parse_args(argv)

    rows = read_map(args.map)
    errors: list[str] = []
    passes = 0

    def check(label: str, ok: bool, detail: str = "") -> None:
        nonlocal passes
        if ok:
            passes += 1
        else:
            errors.append(label + (": " + detail if detail else ""))

    # Source/header text: resolve logical source paths through the unit manifest.
    unit_rows = us.load_units()
    idx = us.SourceIndex(unit_rows)
    src_text = {}
    for row in unit_rows:
        src_text[ROOT / row.source] = idx.body(row.unit).decode("utf-8", errors="replace")
    code_text = {p: strip_literals(t) for p, t in src_text.items()}
    file_tokens = {p: Counter(IDENT_RE.findall(t)) for p, t in code_text.items()}
    all_tokens: Counter = Counter()
    for c in file_tokens.values():
        all_tokens.update(c)

    expected_counts = {"decomp": 1024, "special": 3, "extra": 8, "extra_alias": 95}
    counts = Counter(r.kind for r in unit_rows)
    check("unit manifest rows", len(unit_rows) == 1130, str(len(unit_rows)))
    check("unit kind counts", dict(counts) == expected_counts, f"{dict(counts)}")
    clusters = {r.cluster for r in unit_rows}
    check("cluster count", len(clusters) == 26, str(len(clusters)))
    check("cluster block coverage", all(
        set(idx.cluster_units(c)) == {r.unit for r in unit_rows if r.cluster == c}
        for c in clusters
    ))
    lab_path = ROOT / "src" / "lab_alias_map.tsv"
    lab_rows = [
        l for l in lab_path.read_text(encoding="utf-8").splitlines()
        if l and not l.startswith("#")
    ] if lab_path.is_file() else []
    check("lab alias map rows", len(lab_rows) == 95, str(len(lab_rows)))
    stems = [r.object_stem for r in unit_rows if r.object_stem]
    check("object stems unique", len(stems) == len(set(stems)), str(len(stems)))
    protos = PROTOS.read_text(encoding="utf-8", errors="replace") if PROTOS.is_file() else ""
    globals_rel = GLOBALS_REL.read_text(encoding="utf-8", errors="replace") if GLOBALS_REL.is_file() else ""
    globals_h = GLOBALS.read_text(encoding="utf-8", errors="replace") if GLOBALS.is_file() else ""
    globals_rel_lines = {}
    for line in globals_rel.splitlines():
        m = re.match(r"\s*#\s*define\s+([A-Za-z_]\w*)\s+(.*)$", line)
        if m: globals_rel_lines[m.group(1)] = m.group(2)
    globals_h_lines = {}
    for line in globals_h.splitlines():
        m = re.match(r"\s*#\s*define\s+([A-Za-z_]\w*)\s+(.*)$", line)
        if m: globals_h_lines[m.group(1)] = m.group(2)

    base_macros = {}
    bm = args.baseline / "global_macros.tsv"
    if bm.is_file():
        for line in bm.read_text(encoding="utf-8").splitlines()[1:]:
            p = line.split("\t")
            if len(p) >= 3:
                base_macros[(p[0], p[1])] = p[2]
    base_local = {}
    bl = args.baseline / "local_defines.tsv"
    if bl.is_file():
        for line in bl.read_text(encoding="utf-8").splitlines()[1:]:
            p = line.split("\t")
            if len(p) >= 3:
                base_local.setdefault((p[0], p[1]), []).append(p[2])

    for r in rows:
        kind, scope, old, new, old_addr, file = r[:6]
        if kind == "func":
            fp = ROOT / file if file else None
            check(f"{old}: source unit exists", bool(fp and fp in src_text), str(file))
            if fp and fp in src_text:
                raw = src_text[fp]
                toks = file_tokens[fp]
                check(f"{old}: new C name defined in source", re.search(r"\b" + re.escape(new) + r"\s*\(", raw) is not None)
                check(f"{old}: asm alias present in source", f'__asm__("{old}")' in raw)
                check(f"{old}: old name absent from source code", toks.get(old, 0) == 0)
                check(f"{old}: file suffix unchanged", fp.name.split("_", 1)[1] == old + ".c")
            check(f"{old}: prototype block guarded by OWN_{old}",
                  re.search(r"#ifndef\s+OWN_" + re.escape(old) + r"\b", protos) is not None)
            check(f"{old}: prototype asm alias", f'__asm__("{old}")' in protos and new in protos)
        elif kind == "global":
            old_rhs = None
            for hp in (str(GLOBALS.relative_to(ROOT)), str(GLOBALS_REL.relative_to(ROOT))):
                if (hp, old) in base_macros:
                    old_rhs = base_macros[(hp, old)]
            cur = globals_rel_lines.get(new)
            if cur is None:
                cur = globals_h_lines.get(new)
            check(f"{old}: new macro exists", cur is not None, new)
            if old_rhs is not None and cur is not None:
                check(f"{old}: macro RHS unchanged", cur == old_rhs, f"{cur!r} != {old_rhs!r}")
            check(f"{old}: old macro absent from headers",
                  old not in globals_rel_lines and old not in globals_h_lines)
            check(f"{old}: old name absent from source code", all_tokens.get(old, 0) == 0)
        elif kind in ("local", "param", "static"):
            fp = ROOT / file if file else None
            check(f"{old}: source unit exists", bool(fp and fp in src_text), str(file))
            if fp and fp in src_text:
                toks = file_tokens[fp]
                check(f"{old}: old local absent in {file}", toks.get(old, 0) == 0)
                check(f"{old}: new local present in {file}", toks.get(new, 0) > 0)
                bkey = (os.path.basename(file), old)
                if old.startswith("local_") and bkey in base_local:
                    raw = src_text[fp]
                    cur = set()
                    for m in re.finditer(r"#\s*define\s+" + re.escape(new) + r"\s+([^\r\n]*)", raw):
                        rhs = re.sub(r"/\*.*?\*/|//.*", "", m.group(1)).strip()
                        cur.add(rhs)
                    base_rhs = {re.sub(r"/\*.*?\*/|//.*", "", x).strip() for x in base_local[bkey]}
                    check(f"{old}: __frame RHS preserved", cur == base_rhs,
                          f"{sorted(cur)} vs {sorted(base_rhs)}")

    # Readelf data
    try:
        sec_txt = subprocess.run(["readelf", "-SW", str(args.elf)], capture_output=True, text=True, check=True).stdout
        sym_txt = subprocess.run(["readelf", "-Ws", str(args.elf)], capture_output=True, text=True, check=True).stdout
    except (OSError, subprocess.CalledProcessError) as exc:
        print(f"error: readelf failed: {exc}", file=sys.stderr)
        return 2
    secs = parse_readelf_sections(sec_txt)
    defined, funcs, und = parse_symbols(sym_txt)

    # Unit symbol == defined FUNC
    for row in unit_rows:
        if row.kind != "decomp":
            continue
        check(f"{row.unit}: suffix is a defined FUNC", row.symbol in funcs)
        check(f"{row.unit}: old ELF symbol defined", row.symbol in defined)

    # Golden defined / UND invariants
    base_defined = clean_symset(set((args.baseline / "rebuilt_defined.txt").read_text(encoding="utf-8").splitlines()))
    base_und = clean_symset(set((args.baseline / "rebuilt_und.txt").read_text(encoding="utf-8").splitlines()))
    defined = clean_symset(defined)
    und = clean_symset(und)
    check("defined symbol set unchanged", defined == base_defined,
          f"missing={sorted(base_defined - defined)[:5]} extra={sorted(defined - base_defined)[:5]}")
    check("UND symbol set unchanged", und == base_und,
          f"missing={sorted(base_und - und)[:5]} extra={sorted(und - base_und)[:5]}")
    golden = set((args.baseline / "exported_symbols.txt").read_text(encoding="utf-8").splitlines())
    golden_defined = golden & base_defined
    check("golden names that were defined are still defined", golden_defined <= defined,
          f"missing={sorted(golden_defined - defined)[:5]}")

    # Layout
    base_layout = {}
    for line in (args.baseline / "layout_summary.txt").read_text(encoding="utf-8").splitlines():
        m = re.match(r"(\.\S+)\taddr=0x([0-9a-f]+)\tsize=0x([0-9a-f]+)", line)
        if m:
            base_layout[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    for sec in (".dynstr", ".init", ".text", ".rodata", ".data", ".bss"):
        if sec in base_layout and sec in secs:
            check(f"{sec}: layout unchanged", secs[sec][0] == base_layout[sec][0] and secs[sec][2] == base_layout[sec][1],
                  f"0x{secs[sec][0]:x}/0x{secs[sec][2]:x} vs 0x{base_layout[sec][0]:x}/0x{base_layout[sec][1]:x}")

    # Objects
    expected_objs = {r.object_stem for r in unit_rows if r.kind == "decomp"}
    expected_objs |= {r.object_stem for r in unit_rows if r.kind == "extra"}
    actual_objs = {p.stem for p in (BUILD / "objs").glob("*.o")}
    check("build/objs has no stale objects", actual_objs == expected_objs,
          f"extra={sorted(actual_objs - expected_objs)[:5]} missing={sorted(expected_objs - actual_objs)[:5]}")

    if not args.skip_objects:
        base_hashes = {}
        for line in (args.baseline / "object_hashes.tsv").read_text(encoding="utf-8").splitlines():
            p = line.split("\t")
            if len(p) == 4:
                base_hashes[(p[0], p[1])] = (int(p[2]), p[3])
        cur_hashes = object_hashes(BUILD / "objs")
        diffs = []
        for k, v in base_hashes.items():
            if cur_hashes.get(k) != v:
                diffs.append(k)
        check("object section hashes unchanged", not diffs, f"{len(diffs)} diffs e.g. {diffs[:5]}")

    print(f"summary: {passes} passed, {len(errors)} failed")
    for e in errors[:80]:
        print("  FAIL " + e)
    if len(errors) > 80:
        print(f"  ... {len(errors)-80} more")
    return 0 if not errors else 1


if __name__ == "__main__":
    sys.exit(main())
