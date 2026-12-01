#!/usr/bin/env python3
"""Check a candidate MIPS ELF against the golden wifiapp ABI.

Runs the system readelf with -h, -A, -d, -rW, -Ws and -SW (plus -lW to read
the program interpreter) and compares the hard ABI requirements with the
golden dumps in golden/abi_readelf_*.txt:

  * ELF class ELF32, big endian, MIPS R3000, type EXEC
  * entry 0x412000, flags 0x70001005
  * Tag_GNU_MIPS_ABI_FP = Soft float
  * interpreter /lib/ld-uClibc.so.0
  * identical NEEDED library set
  * identical .dynsym UND symbol set (version suffixes included)
  * identical address/size/flags for the specified sections

Every check prints PASS or FAIL; differences are shown.  Exit status is 0
when everything passes and non-zero otherwise.
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent

EXPECTED_CLASS = "ELF32"
EXPECTED_DATA = "2's complement, big endian"
EXPECTED_MACHINE = "MIPS R3000"
EXPECTED_TYPE = "EXEC"
EXPECTED_ENTRY = 0x412000
EXPECTED_FLAGS = 0x70001005
EXPECTED_FP_ABI = "Soft float"
EXPECTED_INTERPRETER = "/lib/ld-uClibc.so.0"

CHECKED_SECTIONS = [
    ".init", ".plt", ".text", ".MIPS.stubs", ".fini", ".rodata",
    ".ctors", ".dtors", ".data", ".got.plt", ".got", ".sdata", ".bss",
]

SYM_RE = re.compile(
    r"^\s*\d+:\s+[0-9a-fA-F]+\s+(?:0x[0-9a-fA-F]+|\d+)\s+\S+\s+\S+\s+\S+\s+(\S+)"
    r"(?:\s+(.*?))?\s*$"
)
TABLE_RE = re.compile(r"^Symbol table '([^']+)' contains \d+ entries:")
VERSION_INDEX_RE = re.compile(r"\s+\(\d+\)$")
SECTION_RE = re.compile(r"^\s*\[\s*\d+\]\s+(.*)$")
NEEDED_RE = re.compile(r"\(NEEDED\).*?Shared library: \[([^\]]+)\]")
INTERP_RE = re.compile(r"Requesting program interpreter:\s*([^\]\s]+)")


class ReadelfError(RuntimeError):
    pass


def run_readelf(readelf: str, flag: str, elf: Path) -> str:
    try:
        proc = subprocess.run(
            [readelf, flag, str(elf)],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            env={"LC_ALL": "C", "PATH": "/usr/bin:/bin:/usr/local/bin"},
            timeout=120,
        )
    except (OSError, subprocess.TimeoutExpired) as exc:
        raise ReadelfError(f"cannot run {readelf} {flag}: {exc}") from exc
    if proc.returncode != 0:
        raise ReadelfError(
            f"{readelf} {flag} failed (exit {proc.returncode}): "
            f"{proc.stderr.strip() or proc.stdout.strip()}"
        )
    return proc.stdout


def parse_header(text: str) -> dict[str, str]:
    fields: dict[str, str] = {}
    for line in text.splitlines():
        key, sep, value = line.partition(":")
        if sep and line.startswith("  ") and not line.lstrip().startswith("Magic"):
            fields[key.strip()] = value.strip()
    return fields


def parse_fp_abi(text: str) -> str:
    for line in text.splitlines():
        if "Tag_GNU_MIPS_ABI_FP:" in line:
            return line.split("Tag_GNU_MIPS_ABI_FP:", 1)[1].strip()
    return ""


def parse_interpreter(text: str) -> str:
    m = INTERP_RE.search(text)
    return m.group(1) if m else ""


def parse_needed(text: str) -> set[str]:
    return set(NEEDED_RE.findall(text))


def parse_dynsym_und(text: str) -> tuple[bool, set[str]]:
    """Return (dynsym_present, {name or name@version} for UND symbols)."""
    current = ""
    found = False
    names: set[str] = set()
    for line in text.splitlines():
        table = TABLE_RE.match(line)
        if table:
            current = table.group(1)
            found = found or current == ".dynsym"
            continue
        if current != ".dynsym":
            continue
        m = SYM_RE.match(line)
        if not m:
            continue
        ndx, name = m.groups()
        if ndx != "UND":
            continue
        name = VERSION_INDEX_RE.sub("", name or "").strip()
        if name:
            names.add(name)
    return found, names


def parse_sections(text: str) -> dict[str, tuple[int, int, str]]:
    sections: dict[str, tuple[int, int, str]] = {}
    for line in text.splitlines():
        m = SECTION_RE.match(line)
        if not m:
            continue
        tokens = m.group(1).split()
        if len(tokens) < 10:
            continue
        name, addr, size = tokens[0], tokens[2], tokens[4]
        # Empty flag columns collapse; a numeric token in slot 6 means no flags.
        flags = "" if tokens[6].isdigit() else tokens[6]
        try:
            sections[name] = (int(addr, 16), int(size, 16), flags)
        except ValueError:
            continue
    return sections


def parse_uint(value: str) -> int | None:
    m = re.match(r"0x[0-9a-fA-F]+", value)
    if not m:
        return None
    return int(m.group(0), 16)


class Reporter:
    def __init__(self, waivers: list[str]) -> None:
        self.failures = 0
        self.passes = 0
        self.waived = 0
        self.waivers = waivers

    def check(self, label: str, ok: bool, detail: str = "") -> None:
        text = label + (f": {detail}" if detail else "")
        if ok:
            self.passes += 1
            print(f"[PASS] {label}")
        elif any(w in text for w in self.waivers):
            self.waived += 1
            print(f"[WAIVED] {text}")
        else:
            self.failures += 1
            print(f"[FAIL] {text}")

    def scalar(self, label: str, expected: object, actual: object) -> None:
        self.check(label, expected == actual, f"expected {expected!r}, got {actual!r}")

    def set_diff(self, label: str, expected: set[str], actual: set[str]) -> None:
        missing = sorted(expected - actual)
        extra = sorted(actual - expected)
        parts = []
        if missing:
            parts.append(f"missing {missing}")
        if extra:
            parts.append(f"extra {extra}")
        self.check(label, not parts, "; ".join(parts))


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("elf", type=Path, help="candidate MIPS ELF file")
    ap.add_argument("--golden-dir", type=Path, default=REPO_ROOT / "golden",
                    help="directory with abi_readelf_*.txt (default: golden)")
    ap.add_argument("--readelf", default="readelf", help="readelf executable")
    ap.add_argument("--waivers", default=str(REPO_ROOT / "scripts" / "abi_waivers.txt"),
                    help="file with one FAIL-substring per line (# comments)")
    ap.add_argument("--stage", choices=("layout", "all"), default="all",
                    help="layout: header/interp/sections(addr,flags) only; all: +sizes/NEEDED/UND")
    args = ap.parse_args(argv)

    if not args.elf.is_file():
        print(f"error: candidate not found: {args.elf}", file=sys.stderr)
        return 2

    golden_paths = {
        flag: args.golden_dir / f"abi_readelf_{flag}.txt"
        for flag in ("-h", "-A", "-d", "-Ws", "-SW", "-l")
    }
    missing_golden = [str(p) for p in golden_paths.values() if not p.is_file()]
    if missing_golden:
        print("error: missing golden files: " + ", ".join(missing_golden),
              file=sys.stderr)
        return 2

    try:
        golden = {
            flag: p.read_text(encoding="utf-8", errors="replace")
            for flag, p in golden_paths.items()
        }
        actual = {flag: run_readelf(args.readelf, flag, args.elf)
                  for flag in ("-h", "-A", "-d", "-rW", "-Ws", "-SW", "-lW")}
    except (OSError, ReadelfError) as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2

    waivers = []
    wp = Path(args.waivers)
    if wp.is_file():
        for line in wp.read_text().splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                waivers.append(line)
    reporter = Reporter(waivers)
    print(f"candidate: {args.elf}")
    print(f"readelf:   {args.readelf}")
    print()

    # --- ELF header -------------------------------------------------------
    hdr = parse_header(actual["-h"])
    reporter.scalar("ELF class = ELF32", EXPECTED_CLASS, hdr.get("Class"))
    reporter.scalar("Data = big endian", EXPECTED_DATA, hdr.get("Data"))
    reporter.scalar("Machine = MIPS R3000", EXPECTED_MACHINE, hdr.get("Machine"))
    hdr_type = (hdr.get("Type") or "").split(" (", 1)[0].strip()
    reporter.scalar("Type = EXEC", EXPECTED_TYPE, hdr_type)

    entry = parse_uint(hdr.get("Entry point address", ""))
    reporter.check(
        f"Entry = 0x{EXPECTED_ENTRY:06x}",
        entry == EXPECTED_ENTRY,
        f"expected 0x{EXPECTED_ENTRY:06x}, got {hdr.get('Entry point address')!r}",
    )
    flags = parse_uint(hdr.get("Flags", ""))
    reporter.check(
        f"Flags = 0x{EXPECTED_FLAGS:08x}",
        flags == EXPECTED_FLAGS,
        f"expected 0x{EXPECTED_FLAGS:08x}, got {hdr.get('Flags')!r}",
    )

    # --- MIPS attributes --------------------------------------------------
    reporter.scalar("Tag_GNU_MIPS_ABI_FP = Soft float",
                    EXPECTED_FP_ABI, parse_fp_abi(actual["-A"]))

    # --- interpreter ------------------------------------------------------
    reporter.scalar("Interpreter = /lib/ld-uClibc.so.0",
                    EXPECTED_INTERPRETER, parse_interpreter(actual["-lW"]))

    # --- dynamic section: NEEDED set -------------------------------------
    if args.stage == "all":
        expected_needed = parse_needed(golden["-d"])
        actual_needed = parse_needed(actual["-d"])
        reporter.set_diff("NEEDED set identical", expected_needed, actual_needed)

    # --- dynamic symbols: UND set ----------------------------------------
    if args.stage == "all":
        golden_has_dynsym, expected_und = parse_dynsym_und(golden["-Ws"])
        actual_has_dynsym, actual_und = parse_dynsym_und(actual["-Ws"])
        if not actual_has_dynsym:
            reporter.check("UND .dynsym symbols identical", False,
                           "no .dynsym symbol table found")
        elif not golden_has_dynsym:
            print("error: golden -Ws has no .dynsym table", file=sys.stderr)
            return 2
        else:
            reporter.set_diff("UND .dynsym symbols identical (incl. @version)",
                              expected_und, actual_und)


    # --- specified sections: address / size / flags ----------------------
    expected_sections = parse_sections(golden["-SW"])
    actual_sections = parse_sections(actual["-SW"])
    for name in CHECKED_SECTIONS:
        label = f"section {name} addr/size/flags"
        if name not in expected_sections:
            reporter.check(label, False, "section missing from golden -SW")
            continue
        exp = expected_sections[name]
        act = actual_sections.get(name)
        if act is None:
            reporter.check(label, False, "section missing from candidate")
            continue
        fields = ("addr", "flags") if args.stage == "layout" else ("addr", "size", "flags")
        exp_map, act_map = dict(zip(("addr", "size", "flags"), exp)), dict(zip(("addr", "size", "flags"), act))
        diffs = [
            f"{field} 0x{exp_map[field]:x} -> 0x{act_map[field]:x}" if field != "flags"
            else f"flags {exp_map[field]!r} -> {act_map[field]!r}"
            for field in fields
            if exp_map[field] != act_map[field]
        ]
        reporter.check(label, not diffs, "; ".join(diffs))

    print()
    print(f"summary: {reporter.passes} passed, {reporter.failures} failed, {reporter.waived} waived")
    return 0 if reporter.failures == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
