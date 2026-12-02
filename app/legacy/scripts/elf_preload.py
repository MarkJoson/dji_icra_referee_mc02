#!/usr/bin/env python3
"""elf_preload.py - prepend a DT_NEEDED entry to a 32-bit big-endian MIPS ELF.

ld-uClibc in this OpenWrt image ignores LD_PRELOAD at runtime, so the harness
makes the copied loader/wifiapp depend on the device stub directly.  The
first existing DT_NEEDED (the interpreter ld-uClibc) is repurposed for the
stub soname, and ld-uClibc is re-added in the first DT_NULL slot.  Load order
becomes: stub, ld-uClibc, ... so the stub's open/ioctl/read/write interpose
libc for the app's PLT calls.

Usage: elf_preload.py <elf> <soname>   (in place; ELF must be re-runnable)
Prints nothing on success.  Existing md5 gates are the caller's business.
"""
import struct
import sys

DT_NULL, DT_NEEDED, DT_STRTAB, DT_STRSZ = 0, 1, 5, 10
PT_LOAD, PT_DYNAMIC = 1, 2
EHDR = "<16sHHIIIIIHHHHHH"


def die(msg):
    sys.stderr.write("elf_preload: " + msg + "\n")
    sys.exit(1)


def main():
    if len(sys.argv) != 3:
        die("usage: elf_preload.py <elf> <soname>")
    path, soname = sys.argv[1], sys.argv[2].encode() + b"\0"
    data = bytearray(open(path, "rb").read())

    e = struct.unpack_from(EHDR, data, 0)
    if e[0][:4] != b"\x7fELF" or e[0][4] != 1 or e[0][5] != 2:
        die("not a 32-bit big-endian ELF")
    _phoff, _shoff, _flags, _ehsize, phentsize, phnum = struct.unpack_from(">IIIHHH", data, 28)
    phoff = _phoff
    loads, dyn = [], None
    for i in range(phnum):
        off = phoff + i * phentsize
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = \
            struct.unpack_from(">IIIIIIII", data, off)
        if p_type == PT_LOAD:
            loads.append((p_offset, p_filesz, p_vaddr))
        if p_type == PT_DYNAMIC:
            dyn = (p_offset, p_filesz, p_vaddr)
    if dyn is None:
        die("no PT_DYNAMIC")

    def v2o(vaddr):
        for off, filesz, va in loads:
            if va <= vaddr < va + filesz:
                return off + (vaddr - va)
        die("vaddr %#x not in a file-backed PT_LOAD" % vaddr)

    dyn_off, dyn_sz, dyn_va = dyn
    n = dyn_sz // 8
    entries = [struct.unpack_from(">II", data, dyn_off + i * 8) for i in range(n)]
    first_needed = strtab = strsz = None
    for i, (tag, val) in enumerate(entries):
        if tag == DT_NEEDED and first_needed is None:
            first_needed = i
        elif tag == DT_STRTAB:
            strtab = val
        elif tag == DT_STRSZ:
            strsz = val
    if first_needed is None or strtab is None or strsz is None:
        die("need DT_NEEDED + DT_STRTAB + DT_STRSZ")
    if not (2 <= first_needed):
        pass
    null_idx = None
    for i in range(n - 1):
        if entries[i][0] == DT_NULL:
            null_idx = i
            break
    if null_idx is None:
        die("no DT_NULL before end of dynamic table")

    soff = v2o(strtab)
    end = soff + strsz
    # dynstr must have zero padding long enough, inside a mapped segment
    room = 0
    for off, filesz, va in loads:
        if off <= end < off + filesz:
            room = off + filesz - end
            break
    if room < len(soname) + 1:
        die("no dynstr padding (%d bytes needed)" % (len(soname) + 1))
    if any(data[end:end + len(soname) + 1]):
        die("dynstr padding not zero")

    old_interp = None
    for i, (tag, val) in enumerate(entries):
        if tag == DT_NEEDED and val != 0:
            s = bytes(data[soff + val:data.index(b"\0", soff + val)])
            if old_interp is None:
                old_interp = val
            if s == b"ld-uClibc.so.0":
                old_interp = val
                break
    if old_interp is None:
        die("no ld-uClibc NEEDED to relocate")

    sysname_off = strsz
    data[end:end + len(soname)] = soname
    struct.pack_into(">II", data, dyn_off + first_needed * 8, DT_NEEDED, sysname_off)
    struct.pack_into(">II", data, dyn_off + null_idx * 8, DT_NEEDED, old_interp)
    # bump DT_STRSZ
    for i, (tag, _val) in enumerate(entries):
        if tag == DT_STRSZ:
            struct.pack_into(">I", data, dyn_off + i * 8 + 4, strsz + len(soname))
    open(path, "wb").write(data)
    print("preload %s: needed first -> %s, ld-uClibc moved to slot %d" %
          (path, soname.rstrip(b"\0").decode(), null_idx))


if __name__ == "__main__":
    main()
