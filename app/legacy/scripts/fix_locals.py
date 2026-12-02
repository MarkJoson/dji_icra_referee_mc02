#!/usr/bin/env python3
"""Collapse Ghidra stack locals into one frame array with offset macros so
memset/read sizes cannot overlap saved registers."""
import re, sys, pathlib

DECL = re.compile(r'^(\s*)([A-Za-z_][\w ]*?\**)\s+(local_([0-9a-fA-F]+))\s*(\[\s*(\d+)\s*\])?\s*;\s*$', re.M)

def fix(path):
    s = path.read_text(errors='replace')
    decls = list(DECL.finditer(s))
    if not decls: return False
    def size_of(m):
        typ=m.group(2).strip(); n=int(m.group(6)) if m.group(6) else 1
        if '*' in typ: b=4
        elif typ in ('undefined8','unsigned long long','long long'): b=8
        elif typ in ('undefined2','unsigned short','short'): b=2
        elif typ in ('undefined1','unsigned char','char'): b=1
        else: b=4
        return b*n
    offs = [int(m.group(4),16) for m in decls]
    lo, hi = min(offs), max(offs)
    sizes={id(m):size_of(m) for m in decls}
    low_size=[sizes[id(m)] for m in decls if int(m.group(4),16)==lo]
    high_size=[sizes[id(m)] for m in decls if int(m.group(4),16)==hi]
    span = (hi-lo) + max(0x200, max(low_size), max(high_size))
    lines = []
    for m in decls:
        typ = m.group(2).strip(); name=m.group(3); off=int(m.group(4),16)
        n=m.group(6)
        if n: lines.append(f'#define {name} (*( {typ} (*)[{n}] )( __frame + {hi-off} ))')
        else: lines.append(f'#define {name} (*( {typ} * )( __frame + {hi-off} ))')
    block = '  unsigned char __frame[%d];\n' % span + '\n'.join(lines)
    # remove first declaration, replace, remove others
    out=[]; done=False
    for m in decls:
        pass
    s2 = s[:decls[0].start()] + block + s[decls[0].end():]
    # remove remaining declarations (positions shift; re-search)
    for _ in range(len(decls)-1):
        m = DECL.search(s2, s2.find('__frame')+len('__frame'))
        # skip macros lines; find next declaration after block
        m = DECL.search(s2, s2.find('#'))
        # find first declaration that is not inside block
        pos = s2.find('\n', s2.find('__frame'))
        m = DECL.search(s2, pos)
        if not m: break
        s2 = s2[:m.start()] + s2[m.end():]
    path.write_text(s2)
    return True

for root in sys.argv[1:]:
    n=0
    for f in pathlib.Path(root).glob('*.c'):
        if fix(f): n+=1
    print(root, 'fixed', n)
