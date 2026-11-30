/* 00415414 CommonUiRefresh */

void CommonUiRefresh(int param_1)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  undefined4 uVar4;
  char cVar6;
  int iVar5;
  int iVar7;
  
  uVar2 = *(uint *)(param_1 + 8);
  if ((uVar2 & 3) == 0) {
    return;
  }
  if ((uVar2 & 1) != 0) {
    *(uint *)(param_1 + 8) = uVar2 & 0xfffffffe;
  }
  oled_clear(0);
  if (*(byte *)(param_1 + 5) < *(byte *)(param_1 + 4)) {
    *(byte *)(param_1 + 4) = *(byte *)(param_1 + 5);
  }
  uVar2 = (uint)*(byte *)(param_1 + 4);
  if (uVar2 < 6) {
    iVar5 = 0;
    iVar7 = param_1;
    for (uVar2 = 0; ((uVar2 & 0xff) < (uint)*(byte *)(param_1 + 5) && (uVar2 != 5));
        uVar2 = uVar2 + 1) {
      bVar1 = uVar2 != *(byte *)(param_1 + 4) - 1;
      if (bVar1) {
        uVar4 = *(undefined4 *)(iVar7 + 0x14);
      }
      else {
        uVar4 = *(undefined4 *)(iVar7 + 0x14);
      }
      iVar7 = iVar7 + 4;
      buffer_TextPrintf(0,0,iVar5,!bVar1,uVar4);
      iVar5 = iVar5 + 0xc;
    }
  }
  else {
    cVar6 = '0';
    while( true ) {
      uVar2 = uVar2 - 1 & 0xff;
      uVar3 = (uint)*(byte *)(param_1 + 4);
      if (5 < (int)(uVar3 - uVar2)) break;
      bVar1 = uVar2 != uVar3 - 1;
      if (bVar1) {
        uVar4 = *(undefined4 *)(param_1 + (uVar2 + 4) * 4 + 4);
      }
      else {
        uVar4 = *(undefined4 *)(param_1 + (uVar3 + 3) * 4 + 4);
      }
      buffer_TextPrintf(0,0,cVar6,!bVar1,uVar4);
      cVar6 = cVar6 + -0xc;
    }
  }
  oled_refresh();
  return;
}


