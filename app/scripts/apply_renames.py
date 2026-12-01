#!/usr/bin/env python3
"""Apply a semantic rename map to the wifiapp rebuild sources.

Map format (TSV, header required):
  kind  scope  old_name  new_name  old_addr  file  occurrences  confidence  status  rationale

Supported kinds:
  func    rename a C function, rename <addr>_<old>.c -> <addr>_<new>.c, update ghidra_protos.h
  global  rename a DAT_/PTR_/UNK_/_DAT/s_ macro in source and in ghidra_globals*.h (RHS preserved)
  local   rename a function-scoped/ file-scoped local
  param   rename a function parameter (same scoping as local)
  const   file-local constant: inject `#define k_... <literal>` and replace anchored occurrences
  static  file-scoped static variable/function name

The script is deliberately conservative: it refuses golden/exported names, C keywords, and
identifier collisions. It never edits src/decomp2, golden/, build/, or link scripts.
"""
from __future__ import annotations

import argparse
import datetime as _dt
import re
import sys
from dataclasses import dataclass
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
BANLIST = BUILD / "rename_baseline" / "banlist.txt"
SYMBOLS = ROOT / "src" / "symbols.tsv"

_INDEX = None


def unit_index() -> us.SourceIndex:
    global _INDEX
    if _INDEX is None:
        _INDEX = us.SourceIndex(us.load_units())
    return _INDEX


def source_exists(path: Path) -> bool:
    if us.MAP.is_file():
        try:
            unit_index().by_unit[Path(path).stem]
            return True
        except KeyError:
            pass
    return Path(path).is_file()


def read_text_any(path: Path) -> str:
    if us.MAP.is_file():
        try:
            return unit_index().text_for(path)
        except KeyError:
            pass
    return Path(path).read_text(encoding="utf-8", errors="replace")


def write_text_any(path: Path, text: str) -> None:
    if us.MAP.is_file():
        try:
            unit_index().by_unit[Path(path).stem]
            unit_index().replace_unit(Path(path).stem, text.encode("utf-8"))
            return
        except KeyError:
            pass
    Path(path).write_text(text, encoding="utf-8")


C_KEYWORDS = set("""auto break case char const continue default do double else enum extern float
for goto if inline int long register restrict return short signed sizeof static struct switch
typedef union unsigned void volatile while _Bool _Complex _Imaginary""".split())
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
NO_PROTO_FUNCS = {
    "FUN_00417828", "FUN_00417ecc", "FUN_00444334",
    "FUN_0044437c", "FUN_004443bc", "FUN_0044440c",
}


@dataclass
class Rename:
    kind: str
    scope: str
    old: str
    new: str
    old_addr: str
    file: str
    occurrences: str
    confidence: str
    status: str
    rationale: str


def read_map(path: Path) -> list[Rename]:
    rows: list[Rename] = []
    with path.open(encoding="utf-8") as fh:
        header = fh.readline().rstrip("\n").split("\t")
        required = ["kind", "scope", "old_name", "new_name", "old_addr", "file",
                    "occurrences", "confidence", "status", "rationale"]
        if header[:len(required)] != required:
            raise SystemExit(f"{path}: unexpected header: {header!r}")
        for line in fh:
            line = line.rstrip("\n")
            if not line or line.startswith("#"):
                continue
            p = line.split("\t")
            if len(p) < len(required):
                p += [""] * (len(required) - len(p))
            r = Rename(*p[:len(required)])
            if r.status.upper() == "DO_NOT_RENAME":
                continue
            rows.append(r)
    return rows


def load_banlist() -> set[str]:
    if BANLIST.is_file():
        return {l.strip() for l in BANLIST.read_text(encoding="utf-8").splitlines() if l.strip()}
    names = set()
    if SYMBOLS.is_file():
        for line in SYMBOLS.read_text(encoding="utf-8").splitlines():
            p = line.split("\t")
            if len(p) >= 5:
                names.add(p[4])
    return names


def source_files() -> list[Path]:
    if us.MAP.is_file():
        return sorted(ROOT / r.source for r in us.load_units())
    return sorted([p for p in DECOMP.glob("[0-9a-f]*.c")] + list(EXTRA.glob("*.c")))


def header_files() -> list[Path]:
    # ghidra_globals*.h are handled line-wise; ghidra_protos.h is handled block-wise.
    out = []
    for p in sorted(INCLUDE.glob("*.h")):
        if p.name in ("ghidra_globals.h", "ghidra_globals_rel.h", "ghidra_protos.h",
                      "named_values.h", "local_ghosts.h"):
            continue
        out.append(p)
    return out


def identifier_set(paths: list[Path]) -> set[str]:
    names: set[str] = set()
    for p in paths:
        try:
            text = read_text_any(p)
        except OSError:
            continue
        names.update(IDENT_RE.findall(strip_literals(text)))
    return names


def strip_literals(text: str) -> str:
    """Blank out strings/chars/comments, preserving offsets and newlines."""
    out = list(text)
    i, n = 0, len(text)
    state = "code"
    while i < n:
        c = text[i]
        if state == "code":
            if c == '"' :
                state = "string"; out[i] = " "
            elif c == "'":
                state = "char"; out[i] = " "
            elif c == "/" and i + 1 < n and text[i+1] == "/":
                state = "line"; out[i] = " "; out[i+1] = " "; i += 1
            elif c == "/" and i + 1 < n and text[i+1] == "*":
                state = "block"; out[i] = " "; out[i+1] = " "; i += 1
        elif state == "string":
            if c == "\\":
                out[i] = " "; i += 1
                if i < n: out[i] = " "
            elif c == '"':
                state = "code"; out[i] = " "
            elif c != "\n":
                out[i] = " "
        elif state == "char":
            if c == "\\":
                out[i] = " "; i += 1
                if i < n: out[i] = " "
            elif c == "'":
                state = "code"; out[i] = " "
            elif c != "\n":
                out[i] = " "
        elif state == "line":
            if c == "\n":
                state = "code"
            else:
                out[i] = " "
        elif state == "block":
            if c == "*" and i + 1 < n and text[i+1] == "/":
                out[i] = " "; out[i+1] = " "; i += 1; state = "code"
            elif c != "\n":
                out[i] = " "
        i += 1
    return "".join(out)


def replace_code_tokens(text: str, repl: dict[str, str]) -> tuple[str, int]:
    """Replace identifiers in code, skipping strings/chars/comments. Returns (text, count)."""
    if not repl:
        return text, 0
    masked = strip_literals(text)
    count = 0
    out = []
    last = 0
    for m in IDENT_RE.finditer(masked):
        name = m.group(0)
        if name not in repl:
            continue
        out.append(text[last:m.start()])
        out.append(repl[name])
        last = m.end()
        count += 1
    out.append(text[last:])
    return "".join(out), count


def replace_all_tokens(text: str, repl: dict[str, str]) -> tuple[str, int]:
    """Replace identifiers everywhere (used for header macro lines only)."""
    count = 0
    def sub(m: re.Match) -> str:
        nonlocal count
        name = m.group(0)
        if name in repl:
            count += 1
            return repl[name]
        return name
    return IDENT_RE.sub(sub, text), count


def find_function_span(text: str, name: str) -> tuple[int, int] | None:
    """Find the span from a function name occurrence through its matching body brace."""
    for m in re.finditer(r"(?<![A-Za-z0-9_])" + re.escape(name) + r"\s*\(", text):
        # find first '{' after the signature, ignoring literals/comments
        masked = strip_literals(text)
        j = masked.find("{", m.start())
        if j < 0:
            continue
        depth = 0
        for k in range(j, len(masked)):
            if masked[k] == "{":
                depth += 1
            elif masked[k] == "}":
                depth -= 1
                if depth == 0:
                    return m.start(), k + 1
        return None
    return None


def apply_function_scope(path: Path, scope: str, repl: dict[str, str], dry_run: bool = False) -> int:
    text = read_text_any(path)
    span = find_function_span(text, scope)
    if span is None:
        return 0
    start, end = span
    body, n = replace_code_tokens(text[start:end], repl)
    if n and not dry_run:
        write_text_any(path, text[:start] + body + text[end:])
    return n


def apply_file_scope(path: Path, repl: dict[str, str], dry_run: bool = False) -> int:
    text = read_text_any(path)
    new_text, n = replace_code_tokens(text, repl)
    if n and not dry_run:
        write_text_any(path, new_text)
    return n


def update_protos(entries: list[Rename], asm_aliases: bool = False) -> tuple[int, list[str]]:
    if not PROTOS.is_file():
        return 0, ["missing ghidra_protos.h"]
    text = PROTOS.read_text(encoding="utf-8", errors="replace")
    changed = 0
    warnings: list[str] = []
    for r in entries:
        old, new = r.old, r.new
        # Exact 3-line block used by the checked-in header.
        pat = re.compile(
            r"#ifndef\s+OWN_" + re.escape(old) + r"\s*\n"
            r"([A-Za-z_][A-Za-z0-9_ \*]*?)\s+" + re.escape(old) + r"\s*\([^)]*\)\s*;\s*\n"
            r"#endif"
        )
        m = pat.search(text)
        if not m:
            warnings.append(f"prototype block not found for {old}")
            continue
        ret = m.group(1).strip()
        if asm_aliases:
            # Keep the old OWN_ guard (file suffix) so -DOWN_<suffix> suppresses this
            # prototype in the defining TU; the source-level asm declaration gives the alias.
            block = f'#ifndef OWN_{old}\n{ret} {new}() __asm__("{old}");\n#endif'
        else:
            block = f"#ifndef OWN_{new}\n{ret} {new}();\n#endif"
        text = text[:m.start()] + block + text[m.end():]
        changed += 1
    if changed:
        PROTOS.write_text(text, encoding="utf-8")
    return changed, warnings


def insert_asm_decl(text: str, old: str, new: str) -> tuple[str, bool]:
    """Insert an exact-signature declaration with __asm__ before the function definition."""
    masked = strip_literals(text)
    for m in re.finditer(r"(?<![A-Za-z0-9_])" + re.escape(new) + r"\s*\(", masked):
        # Find the matching ')' of the parameter list.
        i = masked.find("(", m.start())
        depth = 0
        close = -1
        for k in range(i, len(masked)):
            if masked[k] == "(":
                depth += 1
            elif masked[k] == ")":
                depth -= 1
                if depth == 0:
                    close = k
                    break
        if close < 0:
            continue
        j = masked.find("{", close)
        if j < 0:
            continue
        # Reject a mere declaration: the next non-space char must be '{' (definition).
        if masked[close+1:j].strip():
            continue
        start = max(text.rfind("\n", 0, m.start()),
                    text.rfind(";", 0, m.start()),
                    text.rfind("}", 0, m.start()),
                    text.rfind("{", 0, m.start())) + 1
        sig = text[start:close+1].strip()
        if not sig or new not in sig or "(" not in sig:
            continue
        if "__asm__" in sig:
            return text, True
        decl = f'{sig} __asm__("{old}");\n'
        return text[:start] + decl + text[start:], True
    return text, False


def rename_global_headers(entries: list[Rename]) -> tuple[int, list[str]]:
    changed = 0
    warnings: list[str] = []
    for hp in (GLOBALS, GLOBALS_REL):
        if not hp.is_file():
            continue
        lines = hp.read_text(encoding="utf-8", errors="replace").splitlines(keepends=True)
        out = []
        for line in lines:
            body = line.rstrip("\r\n")
            eol = line[len(body):]
            m = re.match(r"(\s*#\s*define\s+)([A-Za-z_]\w*)([ \t]+)([^\r\n]*)$", body)
            if m:
                prefix, name, sep, rhs = m.groups()
                hit = next((r for r in entries if r.old == name), None)
                if hit:
                    old_rhs = rhs
                    new_body = f"{prefix}{hit.new}{sep}{old_rhs}"
                    nm = re.match(r"(\s*#\s*define\s+)([A-Za-z_]\w*)([ \t]+)([^\r\n]*)$", new_body)
                    if not nm or nm.group(2) != hit.new or nm.group(4) != old_rhs:
                        warnings.append(f"RHS changed for {hit.old} in {hp.name}")
                    line = new_body + eol
                    changed += 1
            out.append(line)
        hp.write_text("".join(out), encoding="utf-8")
    return changed, warnings


def update_file_header(path: Path, old: str, new: str, _addr: str = "") -> None:
    text = read_text_any(path)
    # First line is usually: /* 0043e284 FUN_0043e284 */
    m = re.match(r"^\s*/\*\s*([0-9a-fA-F]+)\s+" + re.escape(old) + r"\s*\*/\s*$", text, re.M)
    if m:
        text = text[:m.start()] + f"/* {m.group(1)} {new} (was {old}) */" + text[m.end():]
        write_text_any(path, text)


def validate(rows: list[Rename], ban: set[str], all_ids: set[str],
             asm_aliases: bool = False) -> list[str]:
    errors: list[str] = []
    old_names = {r.old for r in rows}
    allowed_ban = ban - old_names
    seen_global: dict[str, Rename] = {}
    seen_file: dict[str, Rename] = {}
    for r in rows:
        if r.kind not in ("func", "global", "local", "param", "const", "static"):
            errors.append(f"{r.old}: unsupported kind {r.kind}")
            continue
        if r.new in C_KEYWORDS:
            errors.append(f"{r.old}: new name is a C keyword: {r.new}")
        if not r.new or not re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", r.new):
            errors.append(f"{r.old}: invalid new identifier: {r.new!r}")
            continue
        if r.new in allowed_ban:
            errors.append(f"{r.old}: new name already exists in banlist: {r.new}")
        if r.new in all_ids and r.new not in old_names:
            errors.append(f"{r.old}: new name collides with existing identifier: {r.new}")
        if r.kind in ("func", "global"):
            if r.new in seen_global:
                errors.append(f"{r.old}: duplicate new global name {r.new} (also {seen_global[r.new].old})")
            seen_global[r.new] = r
        if r.kind == "func":
            if not r.old.startswith("FUN_"):
                errors.append(f"{r.old}: func renames must target FUN_ names")
            if r.old in NO_PROTO_FUNCS and r.status.upper() != "FORCE":
                errors.append(f"{r.old}: no prototype; keep DO_NOT_RENAME unless status=FORCE")
            f = ROOT / r.file if r.file else None
            if f is None or not source_exists(f):
                # Derive from old_addr if needed.
                if r.old_addr:
                    cand = DECOMP / f"{int(r.old_addr, 16):08x}_{r.old}.c"
                    f = cand if source_exists(cand) else None
            if f is None:
                errors.append(f"{r.old}: source file not found ({r.file})")
            elif not asm_aliases:
                newname = f"{f.name.split('_', 1)[0]}_{r.new}.c"
                if newname in seen_file:
                    errors.append(f"{r.old}: duplicate new file name {newname}")
                seen_file[newname] = r
                if (f.parent / newname).exists() and (f.parent / newname) != f:
                    errors.append(f"{r.old}: target file already exists: {newname}")
        if r.kind == "global":
            if not re.match(r"^(DAT|PTR|UNK|_DAT|s)_", r.old):
                errors.append(f"{r.old}: global renames must target DAT_/PTR_/UNK_/_DAT/s_ macros")
    return errors


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--map", type=Path, default=ROOT / "src" / "rename_map.tsv")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--validate-only", action="store_true")
    ap.add_argument("--report", type=Path)
    ap.add_argument("--scope-files", action="store_true",
                    help="only edit files named in the map (Wave 2 agent mode); refuse headers")
    ap.add_argument("--asm-aliases", action="store_true",
                    help="preserve old ELF symbol names with __asm__ aliases (layout-preserving)")
    args = ap.parse_args(argv)

    if not args.map.is_file():
        print(f"error: map not found: {args.map}", file=sys.stderr)
        return 2
    rows = read_map(args.map)
    if not rows:
        print("no active rename rows")
        return 0

    # Longest old names first for replacement safety.
    rows.sort(key=lambda r: (-len(r.old), r.old))
    ban = load_banlist()
    paths = source_files() + header_files() + [PROTOS, GLOBALS, GLOBALS_REL]
    all_ids = identifier_set(paths)
    errors = validate(rows, ban, all_ids, asm_aliases=args.asm_aliases)
    if errors:
        print("validation failed:", file=sys.stderr)
        for e in errors:
            print("  " + e, file=sys.stderr)
        return 1
    if args.validate_only:
        print(f"validation ok: {len(rows)} entries")
        return 0

    report_lines: list[str] = []
    stamp = _dt.datetime.now(_dt.timezone.utc).strftime("%Y%m%dT%H%M%SZ")
    report_path = args.report or (BUILD / "rename_batches" / f"apply_{stamp}.log")

    if args.scope_files:
        allowed = {str((ROOT / r.file).resolve()) for r in rows if r.file}
        files = [p for p in source_files() if str(p.resolve()) in allowed]
    else:
        files = source_files()

    funcs = [r for r in rows if r.kind == "func"]
    globals_ = [r for r in rows if r.kind == "global"]
    locals_ = [r for r in rows if r.kind in ("local", "param", "static")]
    consts = [r for r in rows if r.kind == "const"]

    # 1) Source token replacements.
    source_repl = {r.old: r.new for r in funcs + globals_}
    if source_repl:
        for p in files:
            text = read_text_any(p)
            new_text, n = replace_code_tokens(text, source_repl)
            if n:
                if not args.dry_run:
                    write_text_any(p, new_text)
                report_lines.append(f"source\t{p.relative_to(ROOT)}\t{n}")
    # 2) Function-scope locals/params.
    for r in locals_:
        target = ROOT / r.file if r.file else None
        if target is None or not source_exists(target):
            continue
        if args.scope_files and str(target.resolve()) not in {str(p.resolve()) for p in files}:
            continue
        if r.scope and r.scope != "file":
            n = apply_function_scope(target, r.scope, {r.old: r.new}, dry_run=args.dry_run)
        else:
            n = apply_file_scope(target, {r.old: r.new}, dry_run=args.dry_run)
        if n:
            report_lines.append(f"{r.kind}\t{r.file}\t{r.old}->{r.new}\t{n}")
    # 2b) asm-alias declarations and file headers (layout-preserving mode).
    if args.asm_aliases:
        for r in funcs:
            src = ROOT / r.file if r.file else None
            if src is None and r.old_addr:
                cand = DECOMP / f"{int(r.old_addr, 16):08x}_{r.old}.c"
                if source_exists(cand):
                    src = cand
            if src is None or not source_exists(src):
                report_lines.append(f"warn\tfile-not-found\t{r.old}")
                continue
            if args.dry_run:
                report_lines.append(f"asm\t{r.file}\t{r.old}->{r.new}")
                continue
            text = read_text_any(src)
            text2, ok = insert_asm_decl(text, r.old, r.new)
            if ok:
                write_text_any(src, text2)
                report_lines.append(f"asm\t{r.file}\t{r.old}->{r.new}")
            else:
                report_lines.append(f"warn\tasm-decl-not-found\t{r.file}\t{r.old}")
            addr = src.name.split("_", 1)[0]
            update_file_header(src, r.old, r.new, addr)
    # 3) Function prototypes.
    if funcs and not args.scope_files:
        if args.dry_run:
            report_lines.append(f"protos\t<dry-run>\t{len(funcs)}")
        else:
            n, warns = update_protos(funcs, asm_aliases=args.asm_aliases)
            report_lines.append(f"protos\t{PROTOS.relative_to(ROOT)}\t{n}")
            report_lines.extend("warn\t" + w for w in warns)
    # 4) Global header macro lines.
    if globals_ and not args.scope_files:
        if args.dry_run:
            report_lines.append(f"globals\t<dry-run>\t{len(globals_)}")
        else:
            n, warns = rename_global_headers(globals_)
            report_lines.append(f"globals\t<headers>\t{n}")
            report_lines.extend("warn\t" + w for w in warns)
    # 5) File renames (only in non-asm mode; asm mode keeps the old file/symbol name).
    if not args.asm_aliases:
        if us.MAP.is_file():
            for r in funcs:
                report_lines.append(f"warn\tfile-rename-unsupported-in-cluster-mode\t{r.old}")
        for r in funcs:
            if us.MAP.is_file():
                continue
            src = ROOT / r.file if r.file else None
            if src is None or not source_exists(src):
                if r.old_addr:
                    cand = DECOMP / f"{int(r.old_addr, 16):08x}_{r.old}.c"
                    if source_exists(cand):
                        src = cand
            if src is None:
                report_lines.append(f"warn\tfile-not-found\t{r.old}")
                continue
            addr, _ = src.name.split("_", 1)
            dst = src.with_name(f"{addr}_{r.new}.c")
            if not args.dry_run and src != dst:
                src.rename(dst)
                update_file_header(dst, r.old, r.new, addr)
            report_lines.append(f"file\t{src.name}->{dst.name}")
    # 6) Constants are intentionally manual/file-local in Wave 2.
    if consts:
        report_lines.append(f"warn\tconst entries need manual application: {len(consts)}")

    report_path.parent.mkdir(parents=True, exist_ok=True)
    prefix = "DRY-RUN\n" if args.dry_run else ""
    report_path.write_text(prefix + "\n".join(report_lines) + "\n", encoding="utf-8")
    print(f"{'DRY-RUN' if args.dry_run else 'APPLIED'}: {len(rows)} entries")
    for line in report_lines[:40]:
        print(line)
    if len(report_lines) > 40:
        print(f"... {len(report_lines)-40} more lines; report: {report_path}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
