/* 004181b8 FUN_004181b8 */

void FUN_004181b8(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined1 *puVar6;
  
  key_timeout_reset();
  iVar1 = __eqsf2(DAT_0048b0d4,DAT_004472c8);
  if (iVar1 == 0) {
    DAT_0048b0d4 = 0;
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  }
  iVar1 = UiPageGetEvent(param_1,1);
  uVar3 = DAT_0048b0f0;
  if (iVar1 == 0) {
    return;
  }
  uVar2 = __mulsf3(DAT_0048b0f8,DAT_00446434);
  uVar2 = __mulsf3(uVar2,uVar3);
  uVar3 = __mulsf3(uVar2,uVar3);
  uVar3 = __addsf3(uVar3,DAT_00446434);
  iVar1 = __fixsfsi(uVar3);
  oled_clear(0);
  if (99999 < iVar1) {
    iVar1 = 99999;
  }
  buffer_TextPrintf(0,0x56,0,0,CAP_INFO_PAGE_ENERGY,iVar1);
  puVar6 = CAP_INFO_PAGE_TIME;
  uVar3 = __addsf3(DAT_0048b0e8,DAT_00446434);
  uVar3 = __fixunssfsi(uVar3);
  buffer_TextPrintf(0,0,0,0,puVar6,uVar3,0x78);
  puVar6 = CAP_INFO_PAGE_CAP;
  uVar4 = __extendsfdf2(DAT_0048b0f8);
  uVar5 = __extendsfdf2(DAT_0048b0f4);
  buffer_TextPrintf(0,0,0xc,0,puVar6,uVar3,uVar4,uVar5);
  puVar6 = CAP_INFO_PAGE_VOLTAGE;
  uVar4 = __extendsfdf2(DAT_0048b0f0);
  uVar5 = __extendsfdf2(DAT_0048b0ec);
  buffer_TextPrintf(0,0,0x18,0,puVar6,uVar3,uVar4,uVar5);
  puVar6 = CAP_INFO_PAGE_CURRENT;
  uVar4 = __extendsfdf2(DAT_0048b0dc);
  uVar5 = __extendsfdf2(DAT_0048b0d8);
  buffer_TextPrintf(0,0,0x24,0,puVar6,uVar3,uVar4,uVar5);
  puVar6 = CAP_INFO_PAGE_CHARGE;
  uVar3 = __fixunssfsi(DAT_0048b0e4);
  uVar2 = __fixunssfsi(DAT_0048b0e0);
  buffer_TextPrintf(0,0,0x30,0,puVar6,uVar3,uVar2);
  oled_refresh();
  UiPageCleanEvent(param_1,1);
  return;
}


