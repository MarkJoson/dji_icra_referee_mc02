/* 800226c8 FUN_800226c8 */

int FUN_800226c8(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  do {
    if (iVar2 == param_3) {
      return 0;
    }
    iVar1 = (uint)*(byte *)(param_1 + iVar2) - (uint)*(byte *)(param_2 + iVar2);
    iVar2 = iVar2 + 1;
  } while (iVar1 == 0);
  return iVar1;
}


