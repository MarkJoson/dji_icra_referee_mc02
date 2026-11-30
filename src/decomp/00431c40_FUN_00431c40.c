/* 00431c40 FUN_00431c40 */

undefined4 FUN_00431c40(int param_1,undefined4 param_2)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  char cVar1;
  bool bVar2;
  int iVar3;
  undefined4 uVar4;
  char *pcVar5;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  iVar3 = gpio_read(param_2);
  { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_gp",r); }
  bVar2 = iVar3 == 0;
  switch((&DAT_004922c0)[param_1 * 3]) {
  case 0:
    if (bVar2) {
      (&DAT_004922c0)[param_1 * 3] = 1;
    }
    break;
  case 1:
    if (bVar2) {
      (&DAT_004922c0)[param_1 * 3] = 2;
      (&DAT_004922c2)[param_1 * 3] = 0;
    }
    break;
  case 2:
    if (!bVar2) {
      param_1 = param_1 * 3;
      (&DAT_004922c0)[param_1] = 0;
      if ((&DAT_004922c1)[param_1] == '\0') {
        { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r1",r); } return 1;
      }
      (&DAT_004922c1)[param_1] = 0;
      { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r21",r); } return 0x21;
    }
    uVar4 = 0;
    if ((&DAT_004922c2)[param_1 * 3] == '\0') {
      (&DAT_004922c1)[param_1 * 3] = 1;
      uVar4 = 0x10;
    }
    param_1 = param_1 * 3;
    pcVar5 = &DAT_004922c0 + param_1;
    cVar1 = (&DAT_004922c2)[param_1];
    (&DAT_004922c2)[param_1] = cVar1 + 1U;
    if ((byte)(cVar1 + 1U) < 0x50) {
      return uVar4;
    }
    goto LAB_00431d80;
  case 3:
    param_1 = param_1 * 3;
    pcVar5 = &DAT_004922c0 + param_1;
    if (!bVar2) {
LAB_00431da0:
      *pcVar5 = '\0';
      return 0x20;
    }
    cVar1 = (&DAT_004922c2)[param_1];
    (&DAT_004922c2)[param_1] = cVar1 + 1U;
    if ((byte)(cVar1 + 1U) < 0x28) {
      return 0;
    }
LAB_00431d80:
    *pcVar5 = *pcVar5 + '\x01';
LAB_00431dd0:
    pcVar5[2] = '\0';
    return 2;
  case 4:
    param_1 = param_1 * 3;
    pcVar5 = &DAT_004922c0 + param_1;
    if (!bVar2) goto LAB_00431da0;
    if ((byte)((&DAT_004922c2)[param_1] + 1) < 0x14) {
      (&DAT_004922c2)[param_1] = (&DAT_004922c2)[param_1] + 1;
      return 0;
    }
    goto LAB_00431dd0;
  }
  { unsigned r; __asm__ volatile("lw %0,68($30)":"=r"(r)); if(r!=exp_ra) dbgv("fu_r0",r); } return 0;
}


