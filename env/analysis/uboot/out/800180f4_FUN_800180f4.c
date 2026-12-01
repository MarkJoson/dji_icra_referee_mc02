/* 800180f4 FUN_800180f4 */

undefined4 FUN_800180f4(int *param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1[1];
  if (uVar2 != param_2) {
    if (*param_1 == 0) {
      iVar1 = FUN_8001cf14(param_2);
    }
    else {
      iVar1 = FUN_8001d6e4();
    }
    if (iVar1 == 0) {
      if (param_2 != 0) {
        return 0;
      }
      *param_1 = 0;
    }
    else {
      *param_1 = iVar1;
    }
    param_1[1] = param_2;
    if (uVar2 < param_2) {
      FUN_80022610(iVar1 + uVar2,0,param_2 - uVar2);
    }
  }
  return 1;
}


