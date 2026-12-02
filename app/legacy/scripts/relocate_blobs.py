#!/usr/bin/env python3
"""Relocate absolute pointers inside the rebuilt ELF data sections.
usage: relocate_blobs.py ELF [--dry-run] [--report FILE]"""
import argparse, bisect, hashlib, os, re, struct, subprocess, sys, pathlib
ROOT=pathlib.Path(__file__).resolve().parent.parent
import glob as _glob
_SDK=pathlib.Path(os.environ.get("MC02_SDK") or (ROOT.parent/"tools"/"toolchain"/"sdk"))
_TC=sorted(_glob.glob(str(_SDK/"staging_dir"/"toolchain-*")))[0]
OD=_TC+"/bin/mips-openwrt-linux-uclibc-objdump"
G={"code":(0x411ee0,0x446120),"rodata":(0x446180,0x474a98),"data":(0x485000,0x48a7bc),"bss":(0x48a7bc,0x1897f98)}
SECTIONS=[".rodata",".data",".ctors",".dtors",".sdata"]

def run(*a): return subprocess.run(a,capture_output=True,text=True,check=True).stdout

# Golden VA ranges holding packed byte descriptors rather than pointers; a word
# there can accidentally look like an address and must stay untouched.
# Format: one "0xLO 0xHI # comment" per line.
def exclusions():
    f = ROOT/'scripts/reloc_exclude.txt'
    out = []
    if f.exists():
        for l in f.read_text().splitlines():
            l = l.split('#', 1)[0].split()
            if len(l) >= 2: out.append((int(l[0], 16), int(l[1], 16)))
    return out

def new_syms(elf):
    out={}
    for l in run("readelf","-Ws",elf).splitlines():
        p=l.split()
        if len(p)<8: continue
        name=p[7]
        try: addr=int(p[1],16)
        except: continue
        if (p[3]=="FUNC" or name.startswith("__gold_") or name.startswith("LAB_")) and p[6]!="UND": out[name]=addr
    return out

def main():
    ap=argparse.ArgumentParser(); ap.add_argument("elf"); ap.add_argument("--dry-run",action="store_true"); ap.add_argument("--report")
    a=ap.parse_args(); elf=pathlib.Path(a.elf)
    stamp=elf.with_name(elf.name+".reloc_stamp")
    digest=hashlib.sha256(elf.read_bytes()).hexdigest()
    if not a.dry_run and stamp.exists() and stamp.read_text().strip()==digest:
        print("already relocated (stamp matches)")
        return 0
    nm=new_syms(elf)
    old={}
    funcs=[]
    for l in (ROOT/'src/symbols.tsv').read_text().splitlines():
        p=l.split('\t')
        try: old[p[4]]=int(p[0],16)
        except Exception: pass
        if len(p)>=5 and p[2]=='FUNC':
            try: funcs.append((int(p[0],16),int(p[1],16),p[4]))
            except Exception: pass
    funcs.sort()
    # Clustered unit manifest defines the authoritative function boundaries;
    # include the 3 specials (_init/__start/_fini) exactly as the old source
    # filename scan did, otherwise code-offset relocation can shift.
    dstart=[]; dmap={}
    manifest=ROOT/'src/merge_units.tsv'
    if not manifest.is_file():
        raise SystemExit(f"missing {manifest}")
    for line in manifest.read_text().splitlines():
        if not line or line.startswith('#'):
            continue
        p=line.split('\t')
        if len(p)<6 or p[0] not in ('decomp','special'):
            continue
        ga=int(p[4],16); name=p[5]
        if name not in nm:
            raise SystemExit(f"merge_units: {p[1]} symbol {name!r} not defined in {elf}")
        dstart.append(ga); dmap[ga]=nm[name]
    dstart.sort()
    if len(dmap) != 1027:
        raise SystemExit(f"merge_units: expected 1027 decomp/special boundaries, got {len(dmap)}")
    code_map={}
    for name,oldaddr in old.items():
        if name in nm: code_map[oldaddr]=nm[name]
    for ga,t in dmap.items(): code_map[ga]=t
    def containing(v):
        # last function starting at/below v that still covers it; if the
        # address sits in an uncovered gap, attribute it to the preceding
        # function (Ghidra sizes exclude trailing label code).
        best=None; prev=None
        for st,sz,nmorg in funcs:
            if st<=v<st+sz: best=(st,sz,nmorg)
            if st<=v: prev=(st,sz,nmorg)
            elif st>v: break
        return best or prev
    # section table
    secs={}
    for l in run("readelf","-SW",str(elf)).splitlines():
        p=l.split()
        if len(p)>6 and p[1] in SECTIONS and p[2] in ("PROGBITS",):
            secs[p[1]]=(int(p[3],16),int(p[4],16),int(p[5],16))
    bases={k:nm[s] for k,s in [("rodata","__gold_rodata"),("data","__gold_data"),("bss","__gold_bss")]}
    data=bytearray(elf.read_bytes()); rep=[]; counts={}
    def classify(v):
        for k,(lo,hi) in G.items():
            if lo<=v<hi: return k
        return None
    golden_elf=ROOT/'golden'/'wifiapp.elf'
    def dis_insns(exe, a, n=3):
        out=run(OD,"-d","--start-address=0x%x"%a,"--stop-address=0x%x"%(a+4*n),str(exe))
        ins=[]
        for l in out.splitlines():
            m=re.match(r'\s*[0-9a-f]+:\s+(?:[0-9a-f]{8}\s+)?([a-z][a-z0-9.]+)\s*(.*)$', l)
            if m: ins.append((m.group(1), re.sub(r'\s+','',m.group(2))))
        return ins
    _mcache={}
    def insn_match(v, tgt):
        key=v
        if key in _mcache: pat=_mcache[key]
        else:
            pat=dis_insns(golden_elf, v, 3); _mcache[key]=pat
        if not pat: return None
        out=run(OD,"-d","--start-address=0x%x"%tgt,"--stop-address=0x%x"%(tgt+0x4000),str(elf))
        cand=[]
        for l in out.splitlines():
            m=re.match(r'\s*([0-9a-f]+):\s+(?:[0-9a-f]{8}\s+)?([a-z][a-z0-9.]+)\s*(.*)$', l)
            if m: cand.append((int(m.group(1),16), m.group(2), re.sub(r'\s+','',m.group(3))))
        for plen in (3,2,1):
            if len(pat)<plen: continue
            seq=[(p[0],p[1]) for p in pat[:plen]]
            hits=[]
            for i in range(len(cand)-len(seq)+1):
                ok=True
                for k,(op,arg) in enumerate(seq):
                    if cand[i+k][1]!=op or cand[i+k][2]!=arg: ok=False; break
                if ok: hits.append(cand[i][0])
            if len(hits)==1: return hits[0]
            if hits: return hits[0]
        return None
    def relocate(v):
        k=classify(v)
        if k is None: return None,"other"
        if k=="code":
            n=code_map.get(v)
            if n is not None: return n,"code"
            # nearest decompiled function start at/below v
            j=bisect.bisect_right(dstart,v)-1
            if j>=0:
                st=dstart[j]; tgt=dmap[st]
                m=insn_match(v,tgt)
                if m is not None: return m,"code-match"
                return tgt+(v-st),"code-offset"
            return None,"code-unmapped"
        base_old={"rodata":0x446180,"data":0x485000,"bss":0x48a7bc}[k]
        return bases[k]+(v-base_old),k
    # exclusions are golden VAs; translate them into this link's VAs
    ro_shift = bases["rodata"] - 0x446180
    excl = [(lo + ro_shift, hi + ro_shift) for lo, hi in exclusions()]
    for name,(va,off,size) in secs.items():
        for i in range(0,size-3,4):
            if name == ".rodata" and any(lo <= va+i < hi for lo, hi in excl):
                continue
            v=struct.unpack_from(">I",data,off+i)[0]
            nv,kind=relocate(v)
            if nv is None:
                if classify(v): rep.append((name,va+i,v,"-",kind))
                continue
            rep.append((name,va+i,v,nv,kind)); counts[kind]=counts.get(kind,0)+1
            if not a.dry_run: struct.pack_into(">I",data,off+i,nv)
    if a.report:
        with open(a.report,"w") as w:
            for r in rep: w.write("%s\t%x\t%08x\t%s\t%s\n"%r)
    unmapped=sum(1 for r in rep if r[3]=='-')
    print("counts",counts,"unmapped",unmapped)
    if unmapped: print("relocation rejects:"); [print("  %s +0x%x = %08x"%(r[0],r[1],r[2])) for r in rep if r[3]=='-']
    if not a.dry_run and counts:
        elf.write_bytes(data); stamp.write_text(hashlib.sha256(data).hexdigest()+"\n"); print("patched",elf)
    return 1 if unmapped else 0
if __name__=="__main__": sys.exit(main())
