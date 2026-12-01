#!/usr/bin/env python3
"""Generate build/env/qemu-user/stub/rm_guest_stub.c from rm_devstub.c.

Run directly: python3 -I env/qemu/user/stub/gen_guest_stub.py
"""
import os, re
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = Path(os.environ.get("MC02_ROOT") or HERE.parents[4])
OUT = Path(os.environ.get("MC02_BUILD_QEMU_USER") or ROOT / "build" / "env" / "qemu-user") / "stub" / "rm_guest_stub.c"

src = open(HERE / "rm_devstub.c").read()
s = src
s = s.replace('''/*
 * rm_devstub.c - LD_PRELOAD device shim for the RoboMaster MC02 qemu-user
 * harness.  Compile as a host (x86-64) shared object; it is preloaded into
 * qemu-mips, whose libc performs the guest syscalls, so every guest
 * open/ioctl/read/write to the emulated device paths arrives here with a
 * host path already rooted in the sandbox.''', '''/*
 * rm_guest_stub.c - MIPS/uClibc LD_PRELOAD device shim for the RoboMaster MC02
 * qemu-user harness.  GENERATED from scripts/rm_devstub.c by
 * env/qemu/user/stub/gen_guest_stub.py - edit the host stub, not this file.
 *
 * This is the variant that actually runs inside the guest: every guest exec
 * loads it, so wifiapp's open/ioctl/read/write reach a guest address-space
 * implementation.  qemu-mips 8.2 rejects unknown MIPS ioctl numbers itself
 * with ENOTTY and never forwards them, so a host-only shim cannot see the RM
 * ioctls.
 *
 * Backing objects are guest-visible regular files under /out (bound to
 * build/env/qemu-user/qemu_out): oled.ppm for PPM captures and rm_ir_fifo for IR records.''')

start = s.index('/* ------------------------------------------------------------------ */\n/* real libc entry points')
end = s.index('/* ------------------------------------------------------------------ */\n/* bookkeeping')
real_block = '''/* ------------------------------------------------------------------ */
/* raw syscalls (no recursion through our own wrappers)               */
/* ------------------------------------------------------------------ */
#include <sys/syscall.h>
#ifndef __NR_memfd_create
#define __NR_memfd_create 4354
#endif
#define RSYS(nr, ...) syscall(nr, ##__VA_ARGS__)
/* convenience wrappers still referenced where the transform pattern missed */
#define r_close(fd) ((int)RSYS(__NR_close, (fd)))
#define r_read(fd, b, n) ((ssize_t)RSYS(__NR_read, (fd), (b), (n)))
#define r_write(fd, b, n) ((ssize_t)RSYS(__NR_write, (fd), (b), (n)))
#define r_pread(fd, b, n, o) ((ssize_t)RSYS(__NR_pread64, (fd), (b), (n), (o)))
#define r_ioctl(fd, rq, a) ((int)RSYS(__NR_ioctl, (fd), (rq), (a)))
#define r_open(p, f, ...) ((int)RSYS(__NR_open, (p), (f), ##__VA_ARGS__, 0))
#define r_open64(p, f, ...) ((int)RSYS(__NR_open, (p), (f), ##__VA_ARGS__, 0))

'''
s = s[:start] + real_block + s[end:]

repl = [
 ('memfd_create(nm[0] ? nm : "stubmap", 0)', 'RSYS(__NR_memfd_create, nm[0] ? nm : "stubmap", 0)'),
 ('memfd_create("oled", 0)', 'RSYS(__NR_memfd_create, "oled", 0)'),
 ('memfd_create("atsha", 0)', 'RSYS(__NR_memfd_create, "atsha", 0)'),
 ('memfd_create("gpioctl", 0)', 'RSYS(__NR_memfd_create, "gpioctl", 0)'),
 ('r_openat64(dirfd, path, flags, mode)', 'RSYS(__NR_openat, dirfd, path, flags, mode)'),
 ('r_openat(dirfd, path, flags, mode)', 'RSYS(__NR_openat, dirfd, path, flags, mode)'),
 ('r_open64(path, flags, mode)', 'RSYS(__NR_open, path, flags, mode)'),
 ('r_open(path, flags, mode)', 'RSYS(__NR_open, path, flags, mode)'),
 ('r_open(ir_fifo_[0] ? ir_fifo_ : "/out/rm_ir_fifo", O_RDWR)', 'RSYS(__NR_open, ir_fifo_[0] ? ir_fifo_ : "/out/rm_ir_fifo", O_RDWR, 0)'),
 ('r_open("/dev/null", O_RDWR)', 'RSYS(__NR_open, "/dev/null", O_RDWR, 0)'),
 ('r_open(ko, O_RDONLY)', 'RSYS(__NR_open, ko, O_RDONLY, 0)'),
 ('r_open(logp, O_WRONLY | O_CREAT | O_APPEND, 0644)', 'RSYS(__NR_open, logp, O_WRONLY | O_CREAT | O_APPEND, 0644)'),
 ('r_open(".", O_DIRECTORY | O_RDONLY)', 'RSYS(__NR_open, ".", O_DIRECTORY | O_RDONLY, 0)'),
 ('r_open("/dev/urandom", O_RDONLY)', 'RSYS(__NR_open, "/dev/urandom", O_RDONLY, 0)'),
 ('r_close(fd)', 'RSYS(__NR_close, fd)'),
 ('r_read(e->realfd, buf, n)', 'RSYS(__NR_read, e->realfd, buf, n)'),
 ('r_read(fd, p, (size_t)n)', 'RSYS(__NR_read, fd, p, (size_t)n)'),
 ('r_read(fd, buf, n)', 'RSYS(__NR_read, fd, buf, n)'),
 ('r_write(e->realfd, buf, n)', 'RSYS(__NR_write, e->realfd, buf, n)'),
 ('r_write(e->realfd >= 0 ? e->realfd : -1, buf, n)', 'RSYS(__NR_write, e->realfd >= 0 ? e->realfd : -1, buf, n)'),
 ('r_write(logfd_, pre, p)', 'RSYS(__NR_write, logfd_, pre, p)'),
 ('r_write(logfd_, buf, (size_t)n < sizeof buf ? (size_t)n : sizeof buf - 1)', 'RSYS(__NR_write, logfd_, buf, (size_t)n < sizeof buf ? (size_t)n : sizeof buf - 1)'),
 ('r_write(out, hdr, hl)', 'RSYS(__NR_write, out, hdr, hl)'),
 ('r_write(out, row, sizeof row)', 'RSYS(__NR_write, out, row, sizeof row)'),
 ('r_pread(fd, buf, sizeof buf, 0xbe0)', 'RSYS(__NR_pread64, fd, buf, sizeof buf, 0xbe0)'),
 ('r_ioctl(fd, req, arg)', 'RSYS(__NR_ioctl, fd, req, arg)'),
 ('r_sendto(fd, buf, n, flags, (struct sockaddr *)&ss, len)', 'RSYS(__NR_sendto, fd, buf, n, flags, (struct sockaddr *)&ss, len)'),
 ('r_sendto(fd, buf, n, flags, sa, len)', 'RSYS(__NR_sendto, fd, buf, n, flags, sa, len)'),
 ('r_connect(fd, (struct sockaddr *)&ss, len)', 'RSYS(__NR_connect, fd, (struct sockaddr *)&ss, len)'),
 ('r_connect(fd, sa, len)', 'RSYS(__NR_connect, fd, sa, len)'),
 ('r_unlink(ir_fifo_)', 'RSYS(__NR_unlink, ir_fifo_)'),
 ('r_mkfifo(ir_fifo_, 0666)', 'RSYS(__NR_mknod, ir_fifo_, S_IFIFO | 0666, 0)'),
 ('return r_stat(path, st);', 'return (int)RSYS(__NR_stat64, path, st);'),
 ('return r_lstat(path, st);', 'return (int)RSYS(__NR_lstat64, path, st);'),
 ('return r_fstat(fd, st);', 'return (int)RSYS(__NR_fstat64, fd, st);'),
 ('return r_fstat64(fd, st);', 'return (int)RSYS(__NR_fstat64, fd, st);'),
 ('return r_fstatat64(dirfd, path, st, flags);', 'return (int)RSYS(__NR_fstatat64, dirfd, path, st, flags);'),
 ('return r_access(path, mode);', 'return (int)RSYS(__NR_faccessat, AT_FDCWD, path, mode, 0);'),
 ('''        static int (*r_stat64)(const char *, struct stat64 *);
        if (!r_stat64) r_stat64 = dlsym(RTLD_NEXT, "stat64");
        return r_stat64 ? r_stat64(path, st) : -1;''', '        return (int)RSYS(__NR_stat64, path, st);'),
 ('''        static int (*r_lstat64)(const char *, struct stat64 *);
        if (!r_lstat64) r_lstat64 = dlsym(RTLD_NEXT, "lstat64");
        return r_lstat64 ? r_lstat64(path, st) : -1;''', '        return (int)RSYS(__NR_lstat64, path, st);'),
]
for a, b in repl:
    s = s.replace(a, b)

s = s.replace('#include <linux/if_arp.h>', '#include <net/if_arp.h>')
s = s.replace('#include <linux/if.h>\n', '')
old_mark = '''static void mark(const char *m) {
    long n = (long)strlen(m);
    register long rax __asm__("rax") = 1, rdi __asm__("rdi") = 2, rsi __asm__("rsi") = (long)m, rdx __asm__("rdx") = n;
    __asm__ volatile("syscall" : "+r"(rax) : "r"(rdi), "r"(rsi), "r"(rdx) : "rcx", "r11", "memory");
}'''
new_mark = '''static void mark(const char *m) { syscall(SYS_write, 2, m, strlen(m)); }'''
s = s.replace(old_mark, new_mark)
s = re.sub(r'^    R\([^\n]*\n', '', s, flags=re.M)
s = s.replace('#define RSYS(__NR_close, fd) ((int)RSYS(__NR_close, (fd)))',
              '#define r_close(fd) ((int)RSYS(__NR_close, (fd)))')
s = s.replace('mark(r_open ? "stub:ropen-nonnull\\n" : "stub:ropen-NULL\\n");',
              'mark("stub:ropen-macro\\n");')
s = s.replace('mark((void*)r_open == (void*)&open ? "stub:ropen-self\\n" : "stub:ropen-other\\n");',
              'mark("stub:ropen-other\\n");')
OUT.parent.mkdir(parents=True, exist_ok=True)
OUT.write_text(s)
print('written', len(s))
