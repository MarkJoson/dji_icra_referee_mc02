/* 80018488 FUN_80018488 */

int FUN_80018488(int *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = *param_1;
  if (param_2 == -1) {
    param_2 = 1;
  }
  else if (param_2 == 0) {
    param_2 = *(int *)(iVar1 + 0x14);
  }
  return (param_2 + -1) * *(int *)(iVar1 + 0x10) + iVar1 + 0x18;
}


