/* 8032c4c0 FUN_8032c4c0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8032c4c0(void)

{
  uint uVar1;
  char *pcVar2;
  char **ppcVar3;
  undefined4 uVar4;
  char *local_a8;
  undefined4 local_a4;
  undefined4 local_90;
  undefined4 local_8c;
  undefined4 local_78;
  undefined4 local_64;
  undefined4 local_4c;
  undefined1 auStack_30 [4];
  char *local_2c;
  undefined4 local_28;
  
  if (_DAT_80382250 - 9U < 2) {
    uVar1 = (*(uint *)(_DAT_8038224c + 0xac) & 0xf) >> 3;
  }
  else {
    uVar1 = ((*(uint *)(_DAT_8038224c + 0xb0) ^ 0x80) & 0xff) >> 7;
  }
  ppcVar3 = &local_a8;
  if (uVar1 == 0) {
    FUN_80064820(ppcVar3,0,0x74);
    local_a8 = s_ci_hdrc_ar9xxx_802d0fa4;
    local_a4 = 0x100;
    local_8c = 2;
    local_90 = 0x50;
    local_64 = 0xffffffed;
    local_4c = 0xffffffed;
    local_78 = 1;
    FUN_80064820(auStack_30,0,0x28);
    local_2c = s_usb_phy_generic_802d0fb4;
    local_28 = 0xfffffffe;
    FUN_801ddff0(auStack_30);
    uVar4 = 0x74;
    pcVar2 = s_ci_hdrc_802d0fc4;
  }
  else {
    ppcVar3 = (char **)&DAT_80314fa4;
    uVar4 = 0x18;
    pcVar2 = s_ehci_platform_802d0f94;
  }
  FUN_8032c3b0(pcVar2,0xffffffff,0x1b000000,0x200,3,ppcVar3,uVar4);
  return;
}


