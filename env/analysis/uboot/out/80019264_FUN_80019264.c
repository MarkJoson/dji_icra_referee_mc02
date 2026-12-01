/* 80019264 FUN_80019264 */

bool FUN_80019264(int *param_1,undefined1 param_2)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_1[2];
  if (iVar1 < param_1[1] + 1) {
    iVar2 = *param_1;
    param_1[2] = iVar1 + 100;
    iVar1 = FUN_8001d6e4(iVar2,iVar1 + 0x65);
    *param_1 = iVar1;
    if (iVar1 == 0) {
      FUN_8001ccc4(iVar2);
    }
  }
  iVar1 = *param_1;
  if (iVar1 != 0) {
    *(undefined1 *)(iVar1 + param_1[1]) = param_2;
    iVar2 = param_1[1];
    param_1[1] = iVar2 + 1;
    *(undefined1 *)(*param_1 + iVar2 + 1) = 0;
  }
  return iVar1 == 0;
}


