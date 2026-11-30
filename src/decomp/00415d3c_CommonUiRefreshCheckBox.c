/* 00415d3c CommonUiRefreshCheckBox */

void CommonUiRefreshCheckBox(int param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  undefined *puVar3;
  undefined4 uVar4;
  char cVar6;
  int iVar5;
  uint uVar7;
  int iVar8;
  
  uVar1 = *(uint *)(param_1 + 8);
  if ((uVar1 & 3) == 0) {
    return;
  }
  if ((uVar1 & 1) != 0) {
    *(uint *)(param_1 + 8) = uVar1 & 0xfffffffe;
  }
  oled_clear(0);
  if (*(byte *)(param_1 + 5) < *(byte *)(param_1 + 4)) {
    *(byte *)(param_1 + 4) = *(byte *)(param_1 + 5);
  }
  uVar1 = (uint)*(byte *)(param_1 + 4);
  if (uVar1 < 6) {
    iVar5 = 0;
    iVar8 = param_1;
    for (uVar1 = 0; ((uVar1 & 0xff) < (uint)*(byte *)(param_1 + 5) && (uVar1 != 5));
        uVar1 = uVar1 + 1) {
      if (uVar1 == *(byte *)(param_1 + 4) - 1) {
        buffer_TextPrintf(0,0x10,iVar5,1,*(undefined4 *)(iVar8 + 0x14));
        puVar3 = &DAT_0044645c;
        if ((1 << (uVar1 & 0x1f) & param_2) == 0) {
          puVar3 = &DAT_00446454;
        }
        uVar4 = 1;
      }
      else {
        buffer_TextPrintf(0,0x10,iVar5,0,*(undefined4 *)(iVar8 + 0x14));
        puVar3 = &DAT_0044645c;
        if ((1 << (uVar1 & 0x1f) & param_2) == 0) {
          puVar3 = &DAT_00446454;
        }
        uVar4 = 0;
      }
      iVar8 = iVar8 + 4;
      oled_show_picture(0,iVar5,puVar3,uVar4);
      iVar5 = iVar5 + 0xc;
    }
  }
  else {
    cVar6 = '0';
    while( true ) {
      uVar7 = uVar1 - 1;
      uVar1 = uVar7 & 0xff;
      uVar2 = (uint)*(byte *)(param_1 + 4);
      if (5 < (int)(uVar2 - uVar1)) break;
      if (uVar1 == uVar2 - 1) {
        buffer_TextPrintf(0,0x10,cVar6,1,*(undefined4 *)(param_1 + (uVar2 + 3) * 4 + 4));
        puVar3 = &DAT_0044645c;
        if ((1 << (uVar7 & 0x1f) & param_2) == 0) {
          puVar3 = &DAT_00446454;
        }
        uVar4 = 1;
      }
      else {
        buffer_TextPrintf(0,0x10,cVar6,0,*(undefined4 *)(param_1 + (uVar1 + 4) * 4 + 4));
        puVar3 = &DAT_0044645c;
        if ((1 << (uVar7 & 0x1f) & param_2) == 0) {
          puVar3 = &DAT_00446454;
        }
        uVar4 = 0;
      }
      oled_show_picture(0,cVar6,puVar3,uVar4);
      cVar6 = cVar6 + -0xc;
    }
  }
  oled_refresh();
  return;
}


