/* 8032ad54 FUN_8032ad54 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8032ad54(void)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  int extraout_v1;
  undefined4 uVar4;
  undefined **ppuVar5;
  undefined4 uVar6;
  undefined1 auStack_70 [4];
  char *pcStack_6c;
  undefined4 uStack_68;
  undefined4 *puStack_64;
  undefined4 uStack_60;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  undefined4 uStack_38;
  undefined4 uStack_34;
  undefined4 uStack_30;
  uint uStack_28;
  undefined4 uStack_24;
  
  uVar6 = 0x8032ad74;
  uVar1 = FUN_800e8e80(0,&DAT_802d0b9c);
  iVar3 = -0x7fc80000;
  if (0xfffff000 < uVar1) {
    uVar6 = 0x8032ad94;
    FUN_8027adb0(s_unable_to_get_UART_clock__err__l_802d0d08,uVar1);
    iVar3 = extraout_v1;
  }
  iVar2 = *(int *)(iVar3 + 0x2250);
  if (iVar2 - 1U < 3) {
    uVar4 = 0x100;
  }
  else if (iVar2 - 4U < 3) {
    uVar4 = 2;
  }
  else {
    uVar4 = 0x100;
    if ((1 < iVar2 - 7U) && (uVar4 = 2, 1 < iVar2 - 9U)) {
      iVar3 = *(int *)(iVar3 + 0x2250);
      goto LAB_8032adf4;
    }
  }
  uVar6 = 0x8032adcc;
  FUN_800c3058(uVar4);
  iVar3 = *(int *)(iVar3 + 0x2250);
LAB_8032adf4:
  if ((iVar3 - 1U < 8) || (iVar3 - 0xbU < 6)) {
    DAT_803157c4 = FUN_800e9008(uVar1);
    ppuVar5 = &PTR_s_serial8250_80315830;
  }
  else {
    if (1 < iVar3 - 9U) {
      trap(0x3000);
      uStack_3c = 0x200;
      uStack_48 = 0x18060008;
      uStack_40 = 0;
      uStack_38 = 0;
      uStack_34 = 0;
      uStack_30 = 0;
      uStack_44 = 0x1806000f;
      uStack_28 = uVar1;
      uStack_24 = uVar6;
      FUN_80064820(auStack_70,0,0x28);
      pcStack_6c = s_ath79_wdt_802d0d2c;
      puStack_64 = &uStack_48;
      uStack_68 = 0xffffffff;
      uStack_60 = 1;
      FUN_801ddff0(auStack_70);
      return;
    }
    _DAT_8038215c = FUN_800e9008(uVar1);
    ppuVar5 = &PTR_s_ar933x_uart_80314940;
  }
  FUN_801ddfbc(ppuVar5);
  return;
}


