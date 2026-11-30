/* 00441fc0 fix_system */

undefined4 fix_system(char *param_1)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int iVar1;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (getenv("RM_FAST")) { unsigned r; system(param_1); __asm__ volatile("lw %0,60($30)":"=r"(r)); dbgv("fx_fast",r); dbgv("fx_fe",exp_ra); return 0; }
  if (DAT_01893758 == '\0') {
    iVar1 = pthread_mutex_init((pthread_mutex_t *)&DAT_01893740,(pthread_mutexattr_t *)0x0);
    if (iVar1 != 0) {
      return 0xffffffff;
    }
    DAT_01893758 = '\x01';
  }
  pthread_mutex_lock((pthread_mutex_t *)&DAT_01893740); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_lk",r); }
  system(param_1); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_sys",r); dbgv("fx_exp",exp_ra);} }
  pthread_mutex_unlock((pthread_mutex_t *)&DAT_01893740); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_un",r); }
  { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_ret",r); dbgv("fx_e0",exp_ra);} } return 0;
}


