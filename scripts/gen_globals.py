#!/usr/bin/env python3
"""Generate address macros for globals, choosing a type from usage."""
import re, pathlib, sys
root = pathlib.Path(__file__).resolve().parent.parent
texts = [f.read_text(errors='replace') for f in (root/'src/decomp').glob('*.c')]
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
