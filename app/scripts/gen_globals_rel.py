#!/usr/bin/env python3
"""Legacy address-macro generator (pre-rename); see docs/CLUSTERS.md."""
import re, pathlib, sys
root=pathlib.Path(__file__).resolve().parent.parent
if "--legacy" not in sys.argv and (root/'src/merge_units.tsv').is_file():
    raise SystemExit("gen_globals_rel.py is legacy: headers are frozen after the rename; use --legacy only for archaeology")
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import unit_source as us
rows=us.load_units()
idx=us.SourceIndex(rows)
texts=[text for _row,text in idx.iter_texts()]
pat=re.compile(r'\b((?:DAT|UNK|PTR|_DAT|s)_[A-Za-z0-9_]*?_?([0-9a-fA-F]{5,8}))\b')
tokens={}
objsize={}
for l in (root/'src/symbols.tsv').read_text().splitlines():
    p=l.split('\t')
    if len(p)>=5 and p[2]=='OBJECT':
        tokens[p[4]]=int(p[0],16); objsize[p[4]]=int(p[1])
for t in texts:
    for tok,a in pat.findall(t): tokens[tok]=int(a,16)
joined='\n'.join(texts)
out=[]
for tok,addr in sorted(tokens.items(), key=lambda kv:kv[1]):
    if addr<0x1000: continue
    if re.search(r'\(\*'+re.escape(tok)+r'\)\s*\(', joined) or re.search(r'\*'+re.escape(tok)+r'\s*\(', joined): typ='code'
    elif tok.startswith('PTR'): typ='void*'
    elif re.search(r'\*'+re.escape(tok)+r'\b', joined): typ='unsigned int*'
    elif re.search(re.escape(tok)+r'\s*\[', joined): typ='unsigned char*'
    else: typ='unsigned int'
    if 0x446180 <= addr < 0x474a98:
        expr=f'((unsigned char*)&__gold_rodata + {addr-0x446180})'
    elif 0x485000 <= addr < 0x48a7bc:
        expr=f'((unsigned char*)&__gold_data + {addr-0x485000})'
    elif 0x48a7bc <= addr < 0x1897f98:
        expr=f'((unsigned char*)&__gold_bss + {addr-0x48a7bc})'
    else:
        expr=f'((unsigned char*)(uintptr_t)0x{addr:x})'
    assign_lhs = re.search(r'(?<![=!<>])' + re.escape(tok) + r'\s*=(?!=)', joined) is not None
    # Ghidra `s_` symbols are char arrays: keep array lvalue so they decay to an
    # address (Ghidra assigns them to char* / passes them to strcpy).
    if (objsize.get(tok, 0) > 4 and not assign_lhs) or tok.startswith('s_'):
        n=max(objsize.get(tok,1),1); out.append(f'#define {tok} (*(unsigned char (*)[{n}]){expr})')
    elif typ == 'code':
        # lvalue of type code* (function address); Ghidra writes (*DAT)(...)
        out.append(f'#define {tok} (*(volatile code **){expr})')
    else:
        out.append(f'#define {tok} (*(volatile {typ} *){expr})')
out.append('#define _module_state_errno_fault (*(volatile unsigned int *)((unsigned char*)&__gold_bss + 0x140d7cc))')
(root/'include/ghidra_globals_rel.h').write_text('\n'.join(out)+'\n')
print('rel macros',len(out))
