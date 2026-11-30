/* 00430764 power_mgr_calc_update */

undefined4 power_mgr_calc_update(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined1 uVar4;
  int iVar5;
  
  uVar2 = DAT_0049221c;
  iVar5 = (int)powerCalc;
  if (iVar5 < 1) {
    DAT_01897e6c = __floatsisf((int)DAT_01897e6a);
    return 0;
  }
  DAT_01897e6c = DAT_0049221c;
  iVar1 = __lesf2(DAT_0049221c,0);
  if (0 < iVar1) {
    DAT_01897e70 = 0;
    uVar3 = __floatsisf((int)DAT_01897e6a);
    iVar5 = __gtsf2(uVar2,uVar3);
    if (iVar5 < 1) {
      return 0;
    }
    DAT_01897e6c = uVar3;
    return 0;
  }
  uVar2 = __floatsisf(iVar5);
  uVar3 = __subsf3(DAT_00492218,uVar2);
  uVar3 = __mulsf3(uVar3,DAT_00449868);
  uVar2 = __divsf3(uVar3,uVar2);
  uVar3 = __floatsisf(DAT_01897e78);
  iVar5 = __gtsf2(uVar2,uVar3);
  if (iVar5 < 1) {
    uVar3 = __floatsisf(DAT_01897e76);
    iVar5 = __gtsf2(uVar2,uVar3);
    if (iVar5 < 1) {
      uVar3 = __floatsisf(DAT_01897e74);
      iVar5 = __gtsf2(uVar2,uVar3);
      if (iVar5 < 1) {
        return 1;
      }
      uVar4 = DAT_01897e75;
    }
    else {
      uVar4 = DAT_01897e77;
    }
  }
  else {
    uVar4 = DAT_01897e79;
  }
  uVar2 = __floatsisf(uVar4);
  DAT_01897e70 = __mulsf3(uVar2,DAT_0044afe0);
  return 1;
}


