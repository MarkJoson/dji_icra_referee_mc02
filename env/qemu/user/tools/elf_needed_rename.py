#!/usr/bin/env python3
"""elf_needed_rename.py - rename one DT_NEEDED string of a 32-bit BE MIPS ELF.

uClibc's ld-uClibc ignores LD_PRELOAD at runtime and these ELFs have no dynstr
padding for a new string, so the harness renames an existing NEEDED entry to
"libstub.so" in place.  The stub library declares DT_NEEDED for every library
whose entry is consumed (libpthread/libm/libgcc), so nothing is lost and the
stub is mapped before libc; its open/ioctl/read/write interpose the app PLT.

Usage: elf_needed_rename.py <elf> <slot-soname>
       elf_needed_rename.py rm_deamon libpthread.so.0
       elf_needed_rename.py wifiapp libm.so.0
"""
import struct
import sys

DT_NEEDED, DT_STRTAB, DT_STRSZ = 1, 5, 10
PT_LOAD, PT_DYNAMIC = 1, 2
NEW = b"libstub.so"


def die(m):
    sys.stderr.write("elf_needed_rename: " + m + "\n")
    sys.exit(1)


def main():
    if len(sys.argv) != 3:
        die("usage: elf_needed_rename.py <elf> <slot-soname>")
    path, slot = sys.argv[1], sys.argv[2].encode()
    data = bytearray(open(path, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 2:
        die("not a 32-bit big-endian ELF")
    _phoff, _shoff, _flags, _ehsize, phentsize, phnum = struct.unpack_from(">IIIHHH", data, 28)
    phoff = _phoff
    loads, dyn = [], None
    for i in range(phnum):
        off = phoff + i * phentsize
        t, o, va, pa, fs, ms, fl, al = struct.unpack_from(">IIIIIIII", data, off)
        if t == PT_LOAD:
            loads.append((o, fs, va))
        elif t == PT_DYNAMIC:
            dyn = (o, fs)
    if dyn is None:
        die("no PT_DYNAMIC")

    def v2o(v):
        for off, fs, va in loads:
            if va <= v < va + fs:
                return off + (v - va)
        die("vaddr %#x unmapped" % v)

    doff, dsz = dyn
    n = dsz // 8
    ents = [struct.unpack_from(">II", data, doff + i * 8) for i in range(n)]
    strtab = strsz = None
    needed = []
    for tag, val in ents:
        if tag == DT_STRTAB:
            strtab = val
        elif tag == DT_STRSZ:
            strsz = val
    if strtab is None:
        die("no strtab")
    soff = v2o(strtab)
    for tag, val in ents:
        if tag == DT_NEEDED:
            s = bytes(data[soff + val:data.index(b"\0", soff + val)])
            needed.append((val, s))
            if s == NEW:
                print("%s already depends on libstub.so" % path)
                return
    hit = [x for x in needed if x[1] == slot]
    if not hit:
        die("no NEEDED %r (have %s)" % (slot, b", ".join(s for _, s in needed)))
    voff, old = hit[0]
    if len(old) + 1 < len(NEW):
        die("slot %r shorter than libstub.so" % slot)
    p = soff + voff
    data[p:p + len(NEW) + 1] = NEW + b"\0"
    open(path, "wb").write(data)
    print("%s: NEEDED %s -> libstub.so" % (path, slot.decode()))


if __name__ == "__main__":
    main()
