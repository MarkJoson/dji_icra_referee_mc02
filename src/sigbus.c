/* Emulate Linux/MIPS unaligned load/store handling for qemu-user, which
   raises SIGBUS (real ar71xx kernels emulate these in the ADE handler). */
#include <signal.h>
#include <ucontext.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <errno.h>

void dbgv(const char*, unsigned);
static int quiet;
#define NSP 16
static volatile unsigned hsp[NSP]; static volatile int hdep[NSP];
static int depth_of(uint32_t sp){ int i; for(i=0;i<NSP;i++){ if(hsp[i]==sp){ hdep[i]++; return hdep[i]; } if(hsp[i]==0){ hsp[i]=sp; hdep[i]=1; return 1; } } return 99; }
static void depth_leave(uint32_t sp){ int i; for(i=0;i<NSP;i++) if(hsp[i]==sp){ if(--hdep[i]<=0){ hsp[i]=0; hdep[i]=0;} return; } }
static unsigned char zero_page[0x1000];
static volatile uint32_t cur_pc;
static unsigned char ef_seen[1<<20];
static void ensure_page(uint32_t addr) {
    uintptr_t pg = (uintptr_t)(addr & ~0xfffu);
    if (mprotect((void *)pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        int p1 = errno, r2 = (int)(intptr_t)mmap((void *)pg, 0x1000, PROT_READ | PROT_WRITE | PROT_EXEC,
             MAP_FIXED | MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (r2 != -1) { dbgv("e_repl",(uint32_t)pg); dbgv("e_pc",cur_pc); }
        if (r2 == -1) { unsigned ix=(uint32_t)(pg>>12)&((1u<<20)-1); if(!ef_seen[ix]){ ef_seen[ix]=1; dbgv("ensure_fail",(uint32_t)pg); dbgv("ef_pc",cur_pc); dbgv("e_mprot",(unsigned)p1); dbgv("e_mmaperr",(unsigned)errno);} }
    }
}
static void rd_bytes(uint32_t addr, unsigned char *out, int n) {
    for (int i = 0; i < n; i++) { if (addr + i < 0x1000) out[i] = zero_page[addr + i]; else { ensure_page(addr + i); out[i] = *(volatile unsigned char *)(addr + i); } }
}
static void wr_bytes(uint32_t addr, const unsigned char *in, int n) {
    for (int i = 0; i < n; i++) { if (addr + i < 0x1000) zero_page[addr + i] = in[i]; else { ensure_page(addr + i); *(volatile unsigned char *)(addr + i) = in[i]; } }
}

/* Instructions that execute the following word as a delay slot. */
static int is_branch(uint32_t insn) {
    int op = insn >> 26, rs = (insn >> 21) & 31;
    if (op == 0) { int f = insn & 0x3f; return f == 8 || f == 9; }  /* jr/jalr */
    if (op == 0x11) return rs == 8;                                 /* bc1t/bc1f */
    return (op >= 1 && op <= 7) || (op >= 0x14 && op <= 0x17);
}

/* PC after a branch whose delay slot has executed. */
static uint32_t branch_next(uint32_t b, uint32_t pc, uint64_t *g) {
    int op = b >> 26, rs = (b >> 21) & 31, rt = (b >> 16) & 31;
    if (pc < 0x10000u) { dbgv("bn_pc",pc); dbgv("bn_b",b); }
    int32_t off = (int16_t)(b & 0xffff);
    uint32_t t = (pc + 4) + ((uint32_t)off << 2);
    switch (op) {
    case 2: case 3:                                   /* j/jal */
        t = ((pc + 4) & 0xf0000000u) | ((b & 0x03ffffff) << 2);
        if (op == 3) g[31] = pc + 8;
        return t;
    case 1:                                           /* regimm */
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
    case 0x11: return t;                              /* cop1 branch: assume taken */
    }
    return pc + 8;
}

extern unsigned char __gold_rodata, __gold_data;
static void handler(int sig, siginfo_t *si, void *uc_) {
    ucontext_t *uc = (ucontext_t *)uc_;
    /* qemu MIPS o32 frame: 8-byte pc at uc+32, 8-byte reg slots at uc+40 */
    uint64_t *sc = (uint64_t *)((char *)uc + 32);
    volatile uint64_t pc = sc[0];
    uint64_t *g = sc + 1;
    /* a signal can arrive inside libc with libc's gp; our statics are
       app-gp relative, so restore the application gp first. */
    __asm__ volatile (".set push\n.set noat\nlui $28,%hi(_gp)\naddiu $28,$28,%lo(_gp)\n.set pop");
    { static volatile int bn=0; if ((uint32_t)pc>=0x40f000u && (uint32_t)pc<0x410000u && bn<6) { bn++; uint32_t spn; __asm__ volatile("move %0,$29":"=r"(spn)); dbgv("b_pc",(uint32_t)pc); dbgv("b_g3",(uint32_t)g[3]); dbgv("b_uc36",*(volatile uint32_t*)((char*)uc+36)); dbgv("b_sp",spn); dbgv("b_slot",*(volatile uint32_t*)((char*)spn+3076)); dbgv("b_g29",(uint32_t)g[29]); } }
    if ((uint32_t)pc >= 0x2b000000u && (uint32_t)pc < 0x2e000000u) {
        static volatile int bd=0;
        if (!bd) { bd=1; int f=open("/tmp/bp0.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);
            if (f>=0){ const char *h="0123456789abcdef"; char lb[20];
                uint32_t spv=(uint32_t)g[29]; for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)pc>>sh)&15]; write(f,"pc=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[29]>>sh)&15]; write(f,"sp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[30]>>sh)&15]; write(f,"fp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[31]>>sh)&15]; write(f,"ra=",3); write(f,lb,8); write(f,"\n",1);
                for(int i=-24;i<200;i++){ uint32_t v=*(volatile uint32_t*)(spv+4*i); char x[20]; int n=0;
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((v)>>sh)&15]; x[n++]=' '; int off=(int)(i*4);
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((uint32_t)off>>sh)&15]; x[n++]='\n'; write(f,x,n);} close(f);} }
    }
    if ((uint32_t)pc >= 0x2c000000u && (uint32_t)pc < 0x2e000000u) {
        static volatile int sd=0;
        if (!sd) { sd=1; int f=open("/tmp/sp0.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);
            if (f>=0){ const char *h="0123456789abcdef"; char lb[20];
                uint32_t spv=(uint32_t)g[29]; for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)pc>>sh)&15]; write(f,"pc=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[29]>>sh)&15]; write(f,"sp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[30]>>sh)&15]; write(f,"fp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[31]>>sh)&15]; write(f,"ra=",3); write(f,lb,8); write(f,"\n",1);
                for(int i=-24;i<200;i++){ uint32_t v=*(volatile uint32_t*)(spv+4*i); char x[20]; int n=0;
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((v)>>sh)&15]; x[n++]=' '; int off=(int)(i*4);
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((uint32_t)off>>sh)&15]; x[n++]='\n'; write(f,x,n);} close(f);} }
    }
    if ((uint32_t)pc >= 0x480000u && (uint32_t)pc < 0x4c0000u) {
        static volatile int dd=0;
        if (!dd) { dd=1; int f=open("/tmp/dp0.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);
            if (f>=0){ const char *h="0123456789abcdef"; char lb[20];
                uint32_t spv=(uint32_t)g[29]; for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)pc>>sh)&15]; write(f,"pc=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[29]>>sh)&15]; write(f,"sp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[30]>>sh)&15]; write(f,"fp=",3); write(f,lb,8); write(f,"\n",1);
                for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((uint32_t)g[31]>>sh)&15]; write(f,"ra=",3); write(f,lb,8); write(f,"\n",1);
                for(int i=-24;i<200;i++){ uint32_t v=*(volatile uint32_t*)(spv+4*i); char x[20]; int n=0;
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((v)>>sh)&15]; x[n++]=' '; int off=(int)(i*4);
                    for(int sh=28;sh>=0;sh-=4) x[n++]=h[((uint32_t)off>>sh)&15]; x[n++]='\n'; write(f,x,n);} close(f);} }
    }
    if ((uint32_t)pc == 0u && sig == 11) {
        static volatile int rd=0;
        if (!rd) { rd=1; int f=open("/tmp/ra0.txt",O_WRONLY|O_CREAT|O_TRUNC,0644);
            if (f>=0) { char hb[9]; const char *h="0123456789abcdef"; uint32_t sp=(uint32_t)g[29];
                for (int sh=28;sh>=0;sh-=4) hb[(28-sh)/4]=h[((uint32_t)g[31]>>sh)&15]; hb[8]='\n'; write(f,"ra=",3); write(f,hb,9);
                uint32_t spv2=(uint32_t)g[29]; for(int sh=28;sh>=0;sh-=4) hb[(28-sh)/4]=h[((spv2)>>sh)&15]; write(f,"sp=",3); write(f,hb,9);
                for (int rk=0;rk<32;rk++){ const char *nm=0; if(rk==28)nm="gp"; else if(rk==29)nm="sp"; else if(rk==30)nm="fp"; else if(rk==31)nm="ra"; if(!nm)continue;
                    for(int sh=28;sh>=0;sh-=4) hb[(28-sh)/4]=h[((uint32_t)g[rk]>>sh)&15]; write(f,nm,2); write(f,"=",1); write(f,hb,9); }
                for (int i=-300;i<400;i++){ uint32_t v=*(volatile uint32_t*)(sp+4*i); char lb[16];
                    for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[((v)>>sh)&15]; lb[8]=' '; write(f,lb,9);
                    for(int sh=28;sh>=0;sh-=4) lb[(28-sh)/4]=h[(((uint32_t)(int32_t)(i*4))>>sh)&15]; lb[8]='\n'; write(f,lb,9); }
                close(f); }
            if (getenv("RM_EXIT")) _exit(77); }
    }
    if ((uint32_t)pc < 0x400000u || ((uint32_t)pc >= 0x2b3b9000u && (uint32_t)pc < 0x2e000000u) ||
        ((uintptr_t)pc >= (uintptr_t)&__gold_rodata && (uintptr_t)pc < (uintptr_t)&__gold_data)) {
        dbgv("badpc",(uint32_t)pc); dbgv("badpc_sp",(uint32_t)g[29]); dbgv("badpc_ra",(uint32_t)g[31]);
        for (int i=0;i<512;i++) { uint32_t v=*(volatile uint32_t*)((uint32_t)g[29]+4*i);
            if (v>=0x400000u && v<0x4a2000u) dbgv("stk_ret",v); }
    }
    int depth = depth_of((uint32_t)g[29]);
    /* a signal can arrive inside libc with libc's gp; our statics are
       app-gp relative, so restore the application gp first. */
    __asm__ volatile (".set push\n.set noat\nlui $28,%hi(_gp)\naddiu $28,$28,%lo(_gp)\n.set pop");
    if (!quiet) {
        char b[124]; const char *h = "0123456789abcdef"; int n = 0;
        b[n++] = 'P'; b[n++] = (char)('0' + (depth > 9 ? 9 : depth)); b[n++] = 'N'; b[n++] = h[(sig >> 4) & 15]; b[n++] = h[sig & 15];
        for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((uint32_t)pc >> sh) & 15];
        b[n++] = 'R';
        for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((uint32_t)g[31] >> sh) & 15];
        b[n++] = 'S';
        for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((uint32_t)g[29] >> sh) & 15];
        b[n++] = 'A';
        for (int k2 = 4; k2 <= 7; k2++) { for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((uint32_t)g[k2] >> sh) & 15]; b[n++] = ','; }
        b[n++] = 'C'; for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((unsigned)si->si_code >> sh) & 15];
        b[n++] = 'T';
        for (int sh = 28; sh >= 0; sh -= 4) b[n++] = h[((uint32_t)g[25] >> sh) & 15];
        b[n++] = '\n'; write(2, b, n);
        if ((uint32_t)pc < 0x10000u) {
            char c[160*9+2]; int m=0; uint32_t sp=(uint32_t)g[29];
            for (int i=0;i<160;i++) {
                uint32_t v = *(volatile uint32_t *)(sp + 4*i);
                for (int sh=28;sh>=0;sh-=4) c[m++] = h[(v >> sh) & 15];
                c[m++] = ' ';
            }
            c[m++]='\n'; write(2,c,m);
        }
    }
    volatile uint32_t insn = *(volatile uint32_t *)pc;
    volatile uint32_t br = insn;
    volatile int delayed = is_branch(insn);
    /* Evaluate the branch (and any ra update) BEFORE emulating the delay
       slot: MIPS evaluates the branch condition on pre-delay-slot state. */
    volatile uint32_t np_pre = (uint32_t)pc + 4;
    if (delayed) np_pre = branch_next(br, (uint32_t)pc, g);
    /* When the faulting access sits in a delay slot, uc.pc is the branch. */
    if (delayed) insn = *(volatile uint32_t *)(pc + 4);
    volatile int op = insn >> 26, rs = (insn >> 21) & 31, rt = (insn >> 16) & 31;
    volatile int32_t off = (int16_t)(insn & 0xffff);
    volatile uint32_t addr = (uint32_t)g[rs] + off;
    unsigned char buf[4];
    volatile uint32_t w, k, base;

    if (!quiet) {
        char b[64]; const char *h="0123456789abcdef"; int n=0;
        for (int sh=28;sh>=0;sh-=4) b[n++]=h[((uint32_t)pc>>sh)&15];
        b[n++]=':'; for (int sh=28;sh>=0;sh-=4) b[n++]=h[(insn>>sh)&15]; b[n++]=' '; for (int sh=28;sh>=0;sh-=4) b[n++]=h[((uint32_t)g[29]>>sh)&15]; b[n++]=' '; for (int sh=28;sh>=0;sh-=4) b[n++]=h[((uint32_t)g[31]>>sh)&15]; for (int sh=28;sh>=0;sh-=4) b[n++]=h[((uint32_t)addr>>sh)&15];
        b[n++]='\n'; write(2,b,n);
        if ((uint32_t)pc >= 0x30000000u || (uint32_t)pc < 0x400000u) { dbgv("pc_pw",(uint32_t)pc); dbgv("pc_slot",(uint32_t)(uintptr_t)&pc); }
    }
    int isacc = (op>=0x20 && op<=0x2b) || op==0x2e || op==0x30 || op==0x38;
    if (isacc && addr != (uint32_t)(uintptr_t)si->si_addr) {
        char b[1600]; const char *h="0123456789abcdef"; int n=0;
#define HX(v) do{ for(int sh=28;sh>=0;sh-=4) b[n++]=h[((uint32_t)(v)>>sh)&15]; b[n++]=' '; }while(0)
        b[n++]='!'; HX(pc); HX(insn); HX(addr); HX((uint32_t)(uintptr_t)si->si_addr);
        for (int i=0;i<160;i++) { HX(((uint32_t*)uc)[i]); } b[n++]='\n';
        b[n++]='S'; HX((uint32_t)g[29]); b[n++]='\n';
        write(2,b,n);
        {   /* dump caller stack words to recover the chain */
            char c[160*9+2]; int m=0; uint32_t sp=(uint32_t)g[29];
            for (int i=0;i<160;i++) {
                uint32_t v = *(volatile uint32_t *)(sp + 4*i);
                for (int sh=28;sh>=0;sh-=4) c[m++] = h[(v >> sh) & 15];
                c[m++] = ' ';
            }
            c[m++]='\n'; write(2,c,m);
        }
        _exit(90);
    }
    if (!isacc) { sc[0] = pc + 4; depth_leave((uint32_t)g[29]); return; }
    k = addr & 3; base = addr & ~3u;

    switch (op) {
    case 0x20: { signed char v; rd_bytes(addr, (unsigned char *)&v, 1); g[rt] = (uint32_t)(int32_t)v; break; }
    case 0x24: { unsigned char v; rd_bytes(addr, &v, 1); g[rt] = v; break; }
    case 0x21: { int16_t v; rd_bytes(addr, (unsigned char *)&v, 2); g[rt] = (uint32_t)(int32_t)v; break; }
    case 0x25: { uint16_t v; rd_bytes(addr, (unsigned char *)&v, 2); g[rt] = v; break; }
    case 0x23: rd_bytes(addr, buf, 4); g[rt] = ((uint32_t)buf[0]<<24)|((uint32_t)buf[1]<<16)|((uint32_t)buf[2]<<8)|buf[3]; break;
    case 0x28: buf[0] = (unsigned char)g[rt]; wr_bytes(addr, buf, 1); break;
    case 0x29: buf[0] = (unsigned char)(g[rt] >> 8); buf[1] = (unsigned char)g[rt]; wr_bytes(addr, buf, 2); break;
    case 0x2b: buf[0]=(g[rt]>>24); buf[1]=(g[rt]>>16); buf[2]=(g[rt]>>8); buf[3]=g[rt]; wr_bytes(addr, buf, 4); break;
    case 0x22: { /* LWL: load addr..base+3 into rt high, preserve low k bytes */
        int n = 4 - (int)k; rd_bytes(addr, buf, n); w = 0;
        for (int i = 0; i < n; i++) w |= (uint32_t)buf[i] << (24 - 8*i);
        g[rt] = (k ? (g[rt] & ((1u << (k*8)) - 1)) : 0) | w; break; }
    case 0x26: { /* LWR: load base..addr into rt low, preserve high 3-k bytes */
        int n = (int)k + 1; rd_bytes(addr - k, buf, n); w = 0;
        for (int i = 0; i < n; i++) w |= (uint32_t)buf[i] << (8*(n-1-i));
        g[rt] = (g[rt] & ~((n == 4) ? 0u : ((1u << (n*8)) - 1))) | w; break; }
    case 0x2a: { /* SWL */
        int n = 4 - (int)k; buf[0]=(g[rt]>>24); buf[1]=(g[rt]>>16); buf[2]=(g[rt]>>8); buf[3]=g[rt];
        wr_bytes(addr, buf, n); break; }
    case 0x2e: { /* SWR */
        int n = (int)k + 1; buf[0]=(g[rt]>>24); buf[1]=(g[rt]>>16); buf[2]=(g[rt]>>8); buf[3]=g[rt];
        wr_bytes(addr - k, buf + (4 - n), n); break; }
    case 0x30: /* LL: treat as LW */
        rd_bytes(addr, buf, 4);
        g[rt] = ((uint32_t)buf[0]<<24)|((uint32_t)buf[1]<<16)|((uint32_t)buf[2]<<8)|buf[3];
        break;
    case 0x38: /* SC: store, report success */
        buf[0]=(g[rt]>>24); buf[1]=(g[rt]>>16); buf[2]=(g[rt]>>8); buf[3]=g[rt];
        wr_bytes(addr, buf, 4); g[rt] = 1; break;
    default: _exit(91);
    }
    { uint32_t np = np_pre;
      if (!quiet && (np < 0x400000u || np >= 0x30000000u)) { dbgv("np",np); dbgv("npc",(uint32_t)pc); dbgv("npb",br); dbgv("npd",(unsigned)delayed); }
      sc[0] = np; }
    depth_leave((uint32_t)g[29]);
}

void sigbus_install(void) {
    static char stack[65536];
    stack_t ss; ss.ss_sp = stack; ss.ss_size = sizeof stack; ss.ss_flags = 0;
    struct sigaction sa;
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = handler;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    quiet = getenv("RM_QUIET") != 0;
    { extern int rm_quiet; rm_quiet = quiet; }
    sigaltstack(&ss, 0);
    sa.sa_flags |= SA_ONSTACK;
    sigaction(SIGBUS, &sa, 0);
    sigaction(SIGSEGV, &sa, 0);
    if (!getenv("RM_NO_TRAP")) sigaction(SIGTRAP, &sa, 0);
    sigaction(SIGILL, &sa, 0);
    sigaction(SIGABRT, &sa, 0);
}
