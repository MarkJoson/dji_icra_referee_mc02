/* 8001dccc FUN_8001dccc */

int FUN_8001dccc(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  if (-1 < param_2) {
    if (param_1 < 9) {
      iVar1 = FUN_8001cf14(param_2);
      return iVar1;
    }
    if (param_1 < 0x10) {
      param_1 = 0x10;
    }
    uVar6 = 0x10;
    if (0x16 < (int)(param_2 + 0xbU)) {
      uVar6 = param_2 + 0xbU & 0xfffffff8;
    }
    uVar2 = FUN_8001cf14(param_1 + 0x10 + uVar6);
    if (uVar2 != 0) {
      iVar1 = uVar2 - 8;
      if (param_1 == 0) {
        trap(7);
      }
      if (uVar2 % param_1 == 0) {
        uVar2 = *(uint *)(uVar2 - 4);
        iVar5 = iVar1;
      }
      else {
        iVar5 = (uVar2 + (param_1 - 1) & -param_1) - 8;
        iVar5 = ((uint)(iVar5 - iVar1) < 0x10) * param_1 + iVar5;
        uVar3 = (*(uint *)(uVar2 - 4) & 0xfffffffc) - (iVar5 - iVar1);
        *(uint *)(iVar5 + 4) = uVar3 | 1;
        iVar4 = iVar5 + uVar3;
        *(uint *)(iVar4 + 4) = *(uint *)(iVar4 + 4) | 1;
        *(uint *)(uVar2 - 4) = iVar5 - iVar1 | *(uint *)(uVar2 - 4) & 1;
        FUN_8001ccc4();
        uVar2 = *(uint *)(iVar5 + 4);
      }
      uVar2 = (uVar2 & 0xfffffffc) - uVar6;
      if ((int)uVar2 < 0x10) {
        return iVar5 + 8;
      }
      *(uint *)(iVar5 + uVar6 + 4) = uVar2 | 1;
      *(uint *)(iVar5 + 4) = uVar6 | *(uint *)(iVar5 + 4) & 1;
      FUN_8001ccc4(iVar5 + uVar6 + 8);
      return iVar5 + 8;
    }
  }
  return 0;
}


