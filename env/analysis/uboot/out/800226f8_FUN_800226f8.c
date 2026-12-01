/* 800226f8 FUN_800226f8 */

int FUN_800226f8(int param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar1 = FUN_80022544(param_2);
  if (iVar1 != 0) {
    iVar2 = FUN_80022544(param_1);
    iVar4 = param_1 + iVar2;
    do {
      param_1 = iVar4 - iVar2;
      if (iVar2 < iVar1) {
        return 0;
      }
      iVar3 = FUN_800226c8(param_1,param_2,iVar1);
      iVar2 = iVar2 + -1;
    } while (iVar3 != 0);
  }
  return param_1;
}


