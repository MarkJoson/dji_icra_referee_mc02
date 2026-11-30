/* 00431280 FUN_00431280 */

void FUN_00431280(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  for (iVar1 = 0; iVar1 != param_3; iVar1 = iVar1 + 1) {
    *(char *)(param_1 + iVar1) = *(char *)(param_2 + iVar1) + -3;
  }
  *(char *)(param_1 + iVar1) = '\0';
  return;
}


