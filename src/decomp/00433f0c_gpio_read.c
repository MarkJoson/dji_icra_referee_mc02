/* 00433f0c gpio_read */

int gpio_read(int param_1)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int iVar1;
  ssize_t sVar2;
  char acStack_50 [64];
  char acStack_10 [8];
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  snprintf(acStack_50,0x40,"/sys/class/gpio/gpio%d/value",param_1);
  { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_sn",r); }
  iVar1 = open(acStack_50,0);
  { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_op",r); }
  if (-1 < iVar1) {
    sVar2 = read(iVar1,acStack_10,3);
    { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_rd",r); }
    if (-1 < sVar2) {
      close(iVar1);
      iVar1 = atoi(acStack_10);
      { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_ato",r); }
      return iVar1;
    }
    close(iVar1);
  }
  { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_ret",r); }
  { unsigned r; __asm__ volatile("lw %0,180($30)":"=r"(r)); dbgv("gp_post",r); }
  { unsigned r,sa,sb; __asm__ volatile("lw %0,180($30)":"=r"(r)); __asm__ volatile("move %0,$29":"=r"(sa)); __asm__ volatile("move %0,$30":"=r"(sb)); dbgv("gp_s8",sb); dbgv("gp_sp2",sa); dbgv("gp_slot2",r); { unsigned *q=(unsigned*)((char*)sb+120); int qi; for(qi=0;qi<10;qi++) dbgv("gp_q",q[qi]); } }
  { unsigned ar,sl; __asm__ volatile("move %0,$31":"=r"(ar)); __asm__ volatile("lw %0,180($30)":"=r"(sl)); dbgv("gp_rareg",ar); dbgv("gp_slot3",sl); }
  { unsigned sa2,sb2,r2; __asm__ volatile("move %0,$29":"=r"(sa2)); __asm__ volatile("move %0,$30":"=r"(sb2)); __asm__ volatile("lw %0,180($30)":"=r"(r2)); dbgv("gp_sa2",sa2); dbgv("gp_sb2",sb2); dbgv("gp_r2",r2); }
  return -1;
}


