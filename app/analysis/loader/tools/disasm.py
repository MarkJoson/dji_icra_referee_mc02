#!/usr/bin/env python3
import sys, capstone
d=open(sys.argv[1],'rb').read()
start=int(sys.argv[2],16); end=int(sys.argv[3],16)
base=0x400000
md=capstone.Cs(capstone.CS_ARCH_MIPS, capstone.CS_MODE_MIPS32+capstone.CS_MODE_BIG_ENDIAN)
md.detail=False
for ins in md.disasm(d[start-base:end-base], start):
    print("0x%08x: %-8s %s" % (ins.address, ins.mnemonic, ins.op_str))
