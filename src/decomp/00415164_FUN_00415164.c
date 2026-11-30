/* 00415164 FUN_00415164 */

int FUN_00415164(int_u *param_1)

{
  int iVar1;
  
  if (param_1 == (int_u *)0x0) {
    return 0;
  }
  iVar1 = *param_1;
  if (iVar1 == 0) {
    return 0;
  }
  *param_1 = iVar1 + -1;
  return param_1[iVar1 + 1];
}


