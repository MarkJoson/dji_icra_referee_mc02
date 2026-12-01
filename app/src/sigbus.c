/* qemu-user test harness: emulate the Linux/MIPS unaligned load/store
 * handling performed by the real ar71xx kernel's ADE handler.
 *
 * This file is linked only into build/wifiapp_qemu.elf. It is not part of the
 * faithful rebuild and is never linked into build/wifiapp_rel.elf.
 */
#include <signal.h>
#include <ucontext.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>

static unsigned char zero_page[0x1000];

static int is_branch(uint32_t insn)
{
    int op = insn >> 26, rs = (insn >> 21) & 31;
    if (op == 0) { int f = insn & 0x3f; return f == 8 || f == 9; }
    if (op == 0x11) return rs == 8;
    return (op >= 1 && op <= 7) || (op >= 0x14 && op <= 0x17);
}

static uint32_t branch_next(uint32_t b, uint32_t pc, uint64_t *g)
{
    int op = b >> 26, rs = (b >> 21) & 31, rt = (b >> 16) & 31;
    int32_t off = (int16_t)(b & 0xffff);
    uint32_t t = (pc + 4) + ((uint32_t)off << 2);
    switch (op) {
    case 2: case 3:
        t = ((pc + 4) & 0xf0000000u) | ((b & 0x03ffffff) << 2);
        if (op == 3) g[31] = pc + 8;
        return t;
    case 1:
        if (rt == 0) return ((int32_t)g[rs] < 0) ? t : pc + 8;
        if (rt == 1) return ((int32_t)g[rs] >= 0) ? t : pc + 8;
        if (rt == 0x10) { g[31] = pc + 8; return ((int32_t)g[rs] < 0) ? t : pc + 8; }
        if (rt == 0x11) { g[31] = pc + 8; return ((int32_t)g[rs] >= 0) ? t : pc + 8; }
        return t;
    case 4:  case 0x14: return ((uint32_t)g[rs] == (uint32_t)g[rt]) ? t : pc + 8;
    case 5:  case 0x15: return ((uint32_t)g[rs] != (uint32_t)g[rt]) ? t : pc + 8;
    case 6:  case 0x16: return ((int32_t)g[rs] <= 0) ? t : pc + 8;
    case 7:  case 0x17: return ((int32_t)g[rs] > 0) ? t : pc + 8;
    case 0:
        if ((b & 0x3f) == 8) return g[rs];
        if ((b & 0x3f) == 9) { g[(b >> 11) & 31] = pc + 8; return g[rs]; }
        return pc + 8;
    case 0x11: return t;
    }
    return pc + 8;
}

static void rd_bytes(uint32_t addr, unsigned char *out, int n)
{
    for (int i = 0; i < n; i++) {
        if (addr + i < 0x1000) out[i] = zero_page[addr + i];
        else out[i] = *(volatile unsigned char *)(addr + i);
    }
}

static void wr_bytes(uint32_t addr, const unsigned char *in, int n)
{
    for (int i = 0; i < n; i++) {
        if (addr + i < 0x1000) zero_page[addr + i] = in[i];
        else *(volatile unsigned char *)(addr + i) = in[i];
    }
}

static void log_u32(const char *tag, uint32_t v)
{
    char b[64];
    int n = 0;
    const char *h = "0123456789abcdef";
    while (*tag) b[n++] = *tag++;
    b[n++] = '=';
    for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[(v >> sh) & 15];
    b[n++] = '\n';
    write(2, b, n);
}

static void handler(int sig, siginfo_t *si, void *uc_)
{
    ucontext_t *uc = (ucontext_t *)uc_;
    uint64_t *sc = (uint64_t *)((char *)uc + 32);
    volatile uint64_t pc = sc[0];
    uint64_t *g = sc + 1;
    unsigned char buf[4];
    volatile uint32_t w;

    /* Restore the application gp: the signal may have arrived inside libc. */
    __asm__ volatile (".set push\n.set noat\nlui $28,%hi(_gp)\naddiu $28,$28,%lo(_gp)\n.set pop");

    if ((uint32_t)pc < 0x10000u || (uint32_t)pc >= 0x30000000u) {
        log_u32("qemu_fatal_pc", (uint32_t)pc);
        log_u32("qemu_fatal_sig", (uint32_t)sig);
        log_u32("qemu_fatal_sp", (uint32_t)g[29]);
        log_u32("qemu_fatal_ra", (uint32_t)g[31]);
        log_u32("qemu_fatal_gp", (uint32_t)g[28]);
        log_u32("qemu_fatal_addr", (uint32_t)(uintptr_t)si->si_addr);
        {
            uint32_t sp = (uint32_t)g[29];
            for (int i = 0; i < 48; i++) {
                log_u32("stk", *(volatile uint32_t *)(sp + 4 * i));
            }
        }
        _exit(90);
    }

    volatile uint32_t br = *(volatile uint32_t *)pc;
    volatile int delayed = is_branch(br);
    volatile uint32_t np = pc + 4;
    if (delayed) np = branch_next(br, (uint32_t)pc, g);
    volatile uint32_t insn = delayed ? *(volatile uint32_t *)(pc + 4) : br;
    volatile int op = insn >> 26, rs = (insn >> 21) & 31, rt = (insn >> 16) & 31;
    volatile int32_t off = (int16_t)(insn & 0xffff);
    volatile uint32_t addr = (uint32_t)g[rs] + off;

    switch (op) {
    case 0x20: { signed char v; rd_bytes(addr, (unsigned char *)&v, 1); g[rt] = (uint32_t)(int32_t)v; break; }
    case 0x24: { unsigned char v; rd_bytes(addr, &v, 1); g[rt] = v; break; }
    case 0x21: { int16_t v; rd_bytes(addr, (unsigned char *)&v, 2); g[rt] = (uint32_t)(int32_t)v; break; }
    case 0x25: { uint16_t v; rd_bytes(addr, (unsigned char *)&v, 2); g[rt] = v; break; }
    case 0x23:
        rd_bytes(addr, buf, 4);
        g[rt] = ((uint32_t)buf[0] << 24) | ((uint32_t)buf[1] << 16) | ((uint32_t)buf[2] << 8) | buf[3];
        break;
    case 0x28: buf[0] = (unsigned char)g[rt]; wr_bytes(addr, buf, 1); break;
    case 0x29: buf[0] = (unsigned char)(g[rt] >> 8); buf[1] = (unsigned char)g[rt]; wr_bytes(addr, buf, 2); break;
    case 0x2b: buf[0] = (g[rt] >> 24); buf[1] = (g[rt] >> 16); buf[2] = (g[rt] >> 8); buf[3] = g[rt]; wr_bytes(addr, buf, 4); break;
    case 0x22: { /* LWL */
        int n = 4 - (int)(addr & 3); rd_bytes(addr, buf, n); w = 0;
        for (int i = 0; i < n; i++) w |= (uint32_t)buf[i] << (24 - 8 * i);
        g[rt] = ((addr & 3) ? (g[rt] & ((1u << ((addr & 3) * 8)) - 1)) : 0) | w; break; }
    case 0x26: { /* LWR */
        int n = (int)(addr & 3) + 1; rd_bytes(addr - (addr & 3), buf, n); w = 0;
        for (int i = 0; i < n; i++) w |= (uint32_t)buf[i] << (8 * (n - 1 - i));
        g[rt] = (g[rt] & ~((n == 4) ? 0u : ((1u << (n * 8)) - 1))) | w; break; }
    case 0x2a: { /* SWL */
        int n = 4 - (int)(addr & 3);
        buf[0] = (g[rt] >> 24); buf[1] = (g[rt] >> 16); buf[2] = (g[rt] >> 8); buf[3] = g[rt];
        wr_bytes(addr, buf, n); break; }
    case 0x2e: { /* SWR */
        int n = (int)(addr & 3) + 1;
        buf[0] = (g[rt] >> 24); buf[1] = (g[rt] >> 16); buf[2] = (g[rt] >> 8); buf[3] = g[rt];
        wr_bytes(addr - (addr & 3), buf + (4 - n), n); break; }
    case 0x30: /* LL: treat as LW */
        rd_bytes(addr, buf, 4);
        g[rt] = ((uint32_t)buf[0] << 24) | ((uint32_t)buf[1] << 16) | ((uint32_t)buf[2] << 8) | buf[3];
        break;
    case 0x38: /* SC: store, report success */
        buf[0] = (g[rt] >> 24); buf[1] = (g[rt] >> 16); buf[2] = (g[rt] >> 8); buf[3] = g[rt];
        wr_bytes(addr, buf, 4); g[rt] = 1; break;
    default:
        /* Not an unaligned access: let the default action terminate. */
        signal(sig, SIG_DFL);
        return;
    }
    sc[0] = np;
}

void sigbus_install(void)
{
    static char stack[65536];
    stack_t ss;
    struct sigaction sa;

    ss.ss_sp = stack;
    ss.ss_size = sizeof stack;
    ss.ss_flags = 0;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER | SA_ONSTACK;
    sigaltstack(&ss, 0);
    sigaction(SIGBUS, &sa, 0);
    sigaction(SIGSEGV, &sa, 0);
}
