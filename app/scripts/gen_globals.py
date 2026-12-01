#!/usr/bin/env python3
"""Legacy address-macro generator (pre-rename); see docs/CLUSTERS.md."""
import re, pathlib, sys
root = pathlib.Path(__file__).resolve().parent.parent
if "--legacy" not in sys.argv and (root/'src/merge_units.tsv').is_file():
    raise SystemExit("gen_globals.py is legacy: headers are frozen after the rename; use --legacy only for archaeology")
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import unit_source as us
rows = us.load_units()
idx = us.SourceIndex(rows)
texts = [text for _row, text in idx.iter_texts({"decomp", "special"})]
pat = re.compile(r'\b((?:DAT|UNK|PTR|_DAT|s)_[A-Za-z0-9_]*?_?([0-9a-fA-F]{5,8}))\b')
objs = {}
for l in (root/'src/symbols.tsv').read_text().splitlines():
    p = l.split('\t')
    if len(p) >= 5 and p[2] == 'OBJECT':
        objs[p[4]] = int(p[0], 16)
tokens = dict(objs)
for t in texts:
    for tok, addr in pat.findall(t):
        tokens[tok] = int(addr, 16)
lines = []
for tok, addr in sorted(tokens.items(), key=lambda kv: kv[1]):
    if addr < 0x1000: continue
    joined = '\n'.join(texts)
    if re.search(r'\(\*' + re.escape(tok) + r'\)\s*\(', joined) or re.search(r'\*' + re.escape(tok) + r'\s*\(', joined):
        typ = 'code'
    elif tok.startswith('PTR'):
        typ = 'void*'
    elif re.search(r'\*' + re.escape(tok) + r'\b', joined):
        typ = 'unsigned int*'
    elif re.search(re.escape(tok) + r'\s*\[', joined):
        typ = 'unsigned char*'
    else:
        typ = 'unsigned int'
    lines.append(f'#define {tok} (*(volatile {typ} *)(uintptr_t)0x{addr:x})')
lines.append('#define _module_state_errno_fault (*(volatile unsigned int *)(uintptr_t)0x1897f88)')
(root/'include/ghidra_globals.h').write_text('\n'.join(lines)+'\n')
(root/'include/ghidra_named_objects.h').write_text('/* merged into ghidra_globals.h */\n')
print('macros', len(lines))
