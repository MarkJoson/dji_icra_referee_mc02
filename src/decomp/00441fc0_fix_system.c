/* 00441fc0 fix_system */

undefined4 fix_system(char *cmd)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int rc;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (getenv("RM_FAST")) { unsigned r; system(cmd); __asm__ volatile("lw %0,60($30)":"=r"(r)); dbgv("fx_fast",r); dbgv("fx_fe",exp_ra); return 0; }
  /* Serialize system(cmd) behind g_fix_system_mutex. */
  if (g_fix_system_mutex_inited == '\0') {
    rc = pthread_mutex_init((pthread_mutex_t *)&g_fix_system_mutex,(pthread_mutexattr_t *)0x0);
    if (rc != 0) {
      return 0xffffffff;
    }
    g_fix_system_mutex_inited = '\x01';
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_fix_system_mutex); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_lk",r); }
  system(cmd); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_sys",r); dbgv("fx_exp",exp_ra);} }
  pthread_mutex_unlock((pthread_mutex_t *)&g_fix_system_mutex); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fx_un",r); }
  { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fx_ret",r); dbgv("fx_e0",exp_ra);} } return 0;
}


