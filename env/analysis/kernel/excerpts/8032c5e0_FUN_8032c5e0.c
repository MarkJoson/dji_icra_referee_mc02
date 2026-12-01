/* 8032c5e0 FUN_8032c5e0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_8032c5e0(int param_1,int param_2,int param_3)

{
  undefined4 *puVar1;
  undefined1 *puVar2;
  char *pcVar3;
  undefined4 uVar4;
  undefined4 uVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  undefined4 uVar10;
  
  if (_DAT_80382250 - 1U < 3) {
    FUN_800c2eb4(0x70);
    for (iVar6 = 1000; iVar6 != 0; iVar6 = iVar6 + -1) {
      FUN_800a8988(1000);
    }
    FUN_800c2dbc(0x70);
    _DAT_b8030004 = 0xf0000;
    _DAT_b8030000 = 0x20c00;
    FUN_80094138(&DAT_b8030000);
    for (iVar6 = 900; iVar6 != 0; iVar6 = iVar6 + -1) {
      FUN_800a8988(1000);
    }
    FUN_8032c3b0(s_ohci_platform_802d0fcc,0xffffffff,0x1c000000,0x1000,0xe,0x8038222c,0x14);
    puVar1 = (undefined4 *)&DAT_80314f8c;
LAB_8032c874:
    uVar10 = 0x18;
    pcVar3 = s_ehci_platform_802d0f94;
  }
  else {
    if (_DAT_80382250 != 4) {
      if (_DAT_80382250 - 5U < 2) {
        FUN_800c2eb4(8);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
        FUN_800c2dbc(0x20);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
        FUN_800c2dbc(0x10);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
      }
      else {
        if (_DAT_80382250 - 7U < 2) {
          FUN_800c2eb4(0x400);
          for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
            FUN_800a8988(1000);
          }
          FUN_800c2dbc(0x20);
          for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
            FUN_800a8988(1000);
          }
          FUN_800c2dbc(0x10);
          for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
            FUN_800a8988(1000);
          }
          puVar1 = &DAT_80314fa4;
          DAT_80314fa8 = DAT_80314fa8 & 0xfc;
          goto LAB_8032c874;
        }
        if (1 < _DAT_80382250 - 9U) {
          if (_DAT_80382250 - 0xbU < 3) {
            FUN_800c2eb4(8);
            FUN_800a8988(1000);
            FUN_800c2dbc(0x10);
            FUN_800a8988(1000);
            FUN_800c2dbc(0x800);
            FUN_800a8988(1000);
            FUN_800c2dbc(0x20);
            FUN_800a8988(1000);
            if (2 < _DAT_80382254) {
              DAT_80314fb8 = FUN_800bfe78;
            }
            uVar4 = FUN_8032c4c0();
            return uVar4;
          }
          if (1 < _DAT_80382250 - 0xfU) {
            trap(0x3000);
            iVar6 = 0;
            do {
              if (param_3 <= iVar6) {
                return 1;
              }
              iVar7 = param_1 - iVar6;
              for (iVar8 = 999; iVar8 != -1; iVar8 = iVar8 + -1) {
                if ((_DAT_b8115f18 & 7) == 4) {
                  if (iVar8 == 0) {
                    return 0;
                  }
                  break;
                }
                FUN_800a8988(10);
              }
              puVar2 = (undefined1 *)(param_2 + iVar6);
              iVar6 = iVar6 + 1;
              *puVar2 = (char)(_DAT_b8115f1c >> ((iVar7 % 4 & 3U) << 3));
            } while( true );
          }
          DAT_80314fb8 = FUN_801f0da4;
          FUN_8032c3b0(s_ehci_platform_802d0f94,0,0x1b000000,0x1000,0x30,&DAT_80314fa4,0x18);
          uVar9 = 0x31;
          puVar1 = &DAT_80314fa4;
          uVar10 = 0x18;
          pcVar3 = s_ehci_platform_802d0f94;
          uVar4 = 1;
          uVar5 = 0x1b400000;
          goto LAB_8032ca04;
        }
        FUN_800c2eb4(8);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
        FUN_800c2dbc(0x20);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
        FUN_800c2dbc(0x10);
        for (iVar6 = 10; iVar6 != 0; iVar6 = iVar6 + -1) {
          FUN_800a8988(1000);
        }
      }
      puVar1 = &DAT_80314fa4;
      goto LAB_8032c874;
    }
    FUN_800c2dbc(8);
    FUN_800c2eb4(0x20);
    for (iVar6 = 1000; iVar6 != 0; iVar6 = iVar6 + -1) {
      FUN_800a8988(1000);
    }
    FUN_800c2eb4(8);
    FUN_800c2dbc(0x20);
    _DAT_b8030000 = 3;
    FUN_80094138(&DAT_b8030000);
    puVar1 = (undefined4 *)0x8038222c;
    uVar10 = 0x14;
    pcVar3 = s_ohci_platform_802d0fcc;
  }
  uVar9 = 3;
  uVar4 = 0xffffffff;
  uVar5 = 0x1b000000;
LAB_8032ca04:
  uVar4 = FUN_8032c3b0(pcVar3,uVar4,uVar5,0x1000,uVar9,puVar1,uVar10);
  return uVar4;
}


