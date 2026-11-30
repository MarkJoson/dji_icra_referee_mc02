/* 004164d8 FUN_004164d8 */

undefined4 FUN_004164d8(uint param_1,int param_2)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  bool bVar1;
  uint uVar2;
  uint uVar3;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  if (param_2 == 0) {
    sleepms();
  }
  else {
    uVar3 = 0;
    bVar1 = param_1 != 0;
    do {
      if (!bVar1) {
        { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fd_r0",r); dbgv("fd_e0",exp_ra);} } return 0;
      }
      sleepms(10); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fd_sl",r); }
      uVar3 = uVar3 + 10;
      uVar2 = key_read(); { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra) dbgv("fd_kr",r); }
      bVar1 = uVar3 < param_1;
    } while ((uVar2 & 0x3030303) == 0);
  }
  { unsigned r; __asm__ volatile("lw %0,60($30)":"=r"(r)); if(r!=exp_ra){ dbgv("fd_ret",r); dbgv("fd_exp",exp_ra);} } return 0;
}


