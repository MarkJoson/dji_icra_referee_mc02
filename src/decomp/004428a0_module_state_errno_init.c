/* 004428a0 module_state_errno_init */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void module_state_errno_init(void)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  FILE *__stream;
  char *pcVar1;
  int iVar2;
  size_t sVar3;
  size_t __n;
  undefined *__dest;
  undefined *puVar4;
  char acStack_a0 [132];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  memset(&DAT_01897860,0xff,0x21);
  _module_state_errno_fault = 0;
  DAT_01897f8c = 0;
  DAT_01897f90 = 0;
  DAT_01897f94 = 0;
  __stream = fopen("/etc/robomaster/config/module_state_errno.csv","r");
  if (__stream == (FILE *)0x0) {
    fputs("failed to open file for reading\n",stderr);
    DAT_0048a570 = 0xffffffff;
    { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra) dbgv("mse_mid",r); }
  }
  else {
    memset(&DAT_01893760,0,0x4100);
    __dest = &DAT_01893761;
    do {
      pcVar1 = fgets(acStack_a0,0x80,__stream);
      if (pcVar1 == (char *)0x0) break;
      pcVar1 = strtok(acStack_a0,",");
      iVar2 = atoi(pcVar1);
      pcVar1 = strtok((char *)0x0,",");
      __dest[-1] = (char)iVar2;
      sVar3 = strlen(pcVar1);
      __n = 0x40;
      if ((sVar3 & 0xff) < 0x40) {
        __n = sVar3 & 0xff;
      }
      puVar4 = __dest + 0x41;
      memcpy(__dest,pcVar1,__n);
      __dest = puVar4;
    } while (puVar4 != (undefined *)0x1897861);
    fclose(__stream);
    DAT_0048a570 = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,204($30)":"=r"(r)); if(r!=exp_ra){ dbgv("mse_chg",r); dbgv("mse_exp",exp_ra);} }
  return;
}


