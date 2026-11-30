/* 00442e2c param_init */

int param_init(char *param_1,void *param_2,size_t param_3)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int iVar1;
  int iVar2;
  char acStack_58 [72];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (param_1 == (char *)0x0) {
    param_1 = &DAT_01897890;
  }
  if (param_2 == (void *)0x0) {
    strncpy(param_1,"/etc/robomaster/config/param.dat",0x40);
  }
  else if ((int)param_3 < 0x40) {
    memcpy(param_1,param_2,param_3);
    *(undefined1 *)((int)param_2 + param_3) = 0;
  }
  else {
    memcpy(param_1,param_2,0x40);
    *(undefined1 *)((int)param_2 + 0x3f) = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  iVar1 = open(param_1,0x102,0x1a4);
  *(int_u *)(param_1 + 0x40) = iVar1;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
  iVar2 = -1;
  if (iVar1 < 0) {
    strcpy(acStack_58,param_1);
    strcat(acStack_58,"~");
    iVar2 = rename(acStack_58,param_1);
    if (iVar2 == 0) {
      { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_pre",r); }
  iVar1 = open(param_1,0x102,0x1a4);
      *(int_u *)(param_1 + 0x40) = iVar1;
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_open",r); }
      if (iVar1 == -1) {
        return -1;
      }
    }
  }
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mid",r); }
  FUN_00442cc0(param_1);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_fun",r); }
  iVar1 = pthread_mutex_init((pthread_mutex_t *)(param_1 + 0x44),(pthread_mutexattr_t *)0x0);
  { unsigned r; __asm__ volatile("lw %0,156($30)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_mtx",r); }
  if (iVar1 != 0) {
    iVar2 = -1;
  }
  { unsigned r,sa,sb; __asm__ volatile("lw %0,156($30)":"=r"(r)); __asm__ volatile("move %0,$29":"=r"(sa)); __asm__ volatile("move %0,$30":"=r"(sb));
    if(r!=exp_ra) dbgv("pi_chg_ret",r); if(sa!=sb){ dbgv("pi_sp",sa); dbgv("pi_fp",sb); __asm__ volatile("lw %0,148($29)":"=r"(r)); if(r!=exp_ra) dbgv("pi_chg_sp",r); }
  }
  return iVar2;
}


