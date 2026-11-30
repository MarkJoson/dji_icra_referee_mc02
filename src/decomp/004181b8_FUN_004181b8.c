/* 004181b8 FUN_004181b8 */

void FUN_004181b8(int param_1)

{ extern void dbgv(const char*,unsigned); unsigned exp_ra;
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined1 *puVar6;
  
  { __asm__ volatile("move %0,$31":"=r"(exp_ra)); }
  key_timeout_reset();
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  iVar1 = __eqsf2(DAT_0048b0d4,DAT_004472c8);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  if (iVar1 == 0) {
    DAT_0048b0d4 = 0;
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  }
  iVar1 = UiPageGetEvent(param_1,1);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar3 = DAT_0048b0f0;
  if (iVar1 == 0) {
    { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_r1",r); } return;
  }
  uVar2 = __mulsf3(DAT_0048b0f8,DAT_00446434);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar2 = __mulsf3(uVar2,uVar3);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar3 = __mulsf3(uVar2,uVar3);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar3 = __addsf3(uVar3,DAT_00446434);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  iVar1 = __fixsfsi(uVar3);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  oled_clear(0);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  if (99999 < iVar1) {
    iVar1 = 99999;
  }
  buffer_TextPrintf(0,0x56,0,0,CAP_INFO_PAGE_ENERGY,iVar1);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  puVar6 = CAP_INFO_PAGE_TIME;
  uVar3 = __addsf3(DAT_0048b0e8,DAT_00446434);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar3 = __fixunssfsi(uVar3);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0,0,puVar6,uVar3,0x78);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  puVar6 = CAP_INFO_PAGE_CAP;
  uVar4 = __extendsfdf2(DAT_0048b0f8);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar5 = __extendsfdf2(DAT_0048b0f4);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0xc,0,puVar6,uVar3,uVar4,uVar5);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  puVar6 = CAP_INFO_PAGE_VOLTAGE;
  uVar4 = __extendsfdf2(DAT_0048b0f0);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar5 = __extendsfdf2(DAT_0048b0ec);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x18,0,puVar6,uVar3,uVar4,uVar5);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  puVar6 = CAP_INFO_PAGE_CURRENT;
  uVar4 = __extendsfdf2(DAT_0048b0dc);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar5 = __extendsfdf2(DAT_0048b0d8);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x24,0,puVar6,uVar3,uVar4,uVar5);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  puVar6 = CAP_INFO_PAGE_CHARGE;
  uVar3 = __fixunssfsi(DAT_0048b0e4);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  uVar2 = __fixunssfsi(DAT_0048b0e0);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  buffer_TextPrintf(0,0,0x30,0,puVar6,uVar3,uVar2);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  oled_refresh();
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  UiPageCleanEvent(param_1,1);
  { unsigned r; __asm__ volatile("lw %0,212($30)":"=r"(r)); if(r!=exp_ra) dbgv("cb_chg",r); }
  return;
}


