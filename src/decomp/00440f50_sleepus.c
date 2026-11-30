/* 00440f50 sleepus */

/* WARNING: Removing unreachable block (ram,0x00440f60) */

void sleepus(uint param_1)

{
  extern int rm_quiet;
  int iVar1;
  int_u *piVar2;
  unsigned char __pad16[16]; unsigned char __frame[16];
extern void dbgv(const char*,unsigned);
#define local_18 (*( timeval * )( __frame + 0 ))
  local_18.tv_sec = param_1 / 1000000;
  local_18.tv_usec = param_1 % 1000000;
  { unsigned rr; __asm__ volatile("lw %0,84($30)":"=r"(rr)); if (!rm_quiet || 1) dbgv("sra_in",rr); }
  do {
    iVar1 = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&local_18);
    if (-1 < iVar1) {
      { unsigned rr; __asm__ volatile("lw %0,84($30)":"=r"(rr)); if (!rr) dbgv("sra0",param_1); }
      return;
    }
    piVar2 = __errno_location();
  } while (*piVar2 == 4);
  return;
}


