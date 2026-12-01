/* 80329a28 FUN_80329a28 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80329a28(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  char *pcVar4;
  undefined *puVar5;
  uint in_a3;
  
  DAT_802c94e0 = 0xa0000000;
  _DAT_8038224c = 0xb8060000;
  _DAT_80382244 = 0xb8050000;
  _DAT_80382178 = 0xb8000000;
  uVar2 = _DAT_b8060090 & 0xfff0;
  iVar1 = -0x7fc80000;
  if (uVar2 == 0x130) {
    _DAT_80382250 = 0xf;
    in_a3 = _DAT_b8060090 & 0xf;
    puVar5 = &DAT_802d0ad0;
    goto LAB_80329ca0;
  }
  if (uVar2 < 0x131) {
    if (uVar2 == 0xc0) {
      _DAT_80382250 = 4;
      in_a3 = _DAT_b8060090 & 3;
      puVar5 = (undefined *)0x802d0a78;
      goto LAB_80329ca0;
    }
    if (0xc0 < uVar2) {
      if (uVar2 == 0x110) {
        _DAT_80382250 = 9;
        in_a3 = _DAT_b8060090 & 3;
        puVar5 = (undefined *)0x802d0aa0;
        goto LAB_80329ca0;
      }
      if (uVar2 == 0x120) {
        _DAT_80382250 = 0xb;
        in_a3 = _DAT_b8060090 & 0xf;
        puVar5 = (undefined *)0x802d0ab0;
        goto LAB_80329ca0;
      }
      if (uVar2 == 0x100) {
        _DAT_80382250 = 5;
        in_a3 = _DAT_b8060090 & 3;
        puVar5 = (undefined *)0x802d0a80;
        goto LAB_80329ca0;
      }
      goto LAB_80329c90;
    }
    in_a3 = _DAT_b8060090 >> 2;
    uVar3 = _DAT_b8060090 & 3;
    if (uVar2 == 0xa0) {
      in_a3 = in_a3 & 3;
      if (uVar3 == 1) {
        _DAT_80382250 = 2;
        puVar5 = (undefined *)0x802d0a68;
        goto LAB_80329ca0;
      }
      if (uVar3 == 0) {
        _DAT_80382250 = 1;
        puVar5 = (undefined *)0x802d0a60;
        goto LAB_80329ca0;
      }
      if (uVar3 == 2) {
        _DAT_80382250 = 3;
        puVar5 = (undefined *)0x802d0a70;
        goto LAB_80329ca0;
      }
    }
    else {
      if (uVar2 != 0xb0) goto LAB_80329c90;
      in_a3 = in_a3 & 3;
      if (uVar3 == 0) {
        _DAT_80382250 = 7;
        puVar5 = (undefined *)0x802d0a90;
        goto LAB_80329ca0;
      }
      if (uVar3 == 1) {
        _DAT_80382250 = 8;
        puVar5 = &DAT_802d0a98;
        goto LAB_80329ca0;
      }
    }
  }
  else {
    if (uVar2 == 0x1110) {
      _DAT_80382250 = 10;
      in_a3 = _DAT_b8060090 & 3;
      puVar5 = (undefined *)0x802d0aa8;
      goto LAB_80329ca0;
    }
    if (uVar2 < 0x1111) {
      if (uVar2 == 0x140) {
        _DAT_80382250 = 0xe;
        in_a3 = _DAT_b8060090 & 0xf;
        puVar5 = &DAT_802d0ac8;
        goto LAB_80329ca0;
      }
      if (uVar2 == 0x1100) {
        _DAT_80382250 = 6;
        in_a3 = _DAT_b8060090 & 3;
        puVar5 = (undefined *)0x802d0a88;
        goto LAB_80329ca0;
      }
    }
    else {
      in_a3 = _DAT_b8060090 & 0xf;
      if (uVar2 == 0x1130) {
        _DAT_80382250 = 0x10;
        puVar5 = &DAT_802d0ad8;
        goto LAB_80329ca0;
      }
      if (uVar2 == 0x2120) {
        _DAT_80382250 = 0xd;
        puVar5 = (undefined *)0x802d0ac0;
        goto LAB_80329ca0;
      }
      if (uVar2 == 0x1120) {
        _DAT_80382250 = 0xc;
        puVar5 = (undefined *)0x802d0ab8;
        goto LAB_80329ca0;
      }
    }
LAB_80329c90:
    iVar1 = FUN_8027adb0(s_ath79__unknown_SoC__id_0x_08x_802d0ae0);
  }
  puVar5 = &DAT_802d0a58;
LAB_80329ca0:
  if (*(int *)(iVar1 + 0x2250) - 0xeU < 3) {
    pcVar4 = s_Qualcomm_Atheros_QCA_s_rev__u_802d0b00;
  }
  else {
    pcVar4 = s_Atheros_AR_s_rev__u_802d0b2c;
  }
  _DAT_80382254 = in_a3;
  FUN_80236388(0x80382270,pcVar4,puVar5);
  FUN_8027b198(&DAT_802d0b20,0x80382270);
  FUN_803349d4(0,0x200000,0x8000000);
  FUN_8032a14c();
  _DAT_80382054 = FUN_800c349c;
  _DAT_80382050 = FUN_800c3120;
  _DAT_80388188 = FUN_800c3120;
  return;
}


