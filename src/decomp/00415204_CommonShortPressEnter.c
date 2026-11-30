/* 00415204 CommonShortPressEnter */

void CommonShortPressEnter(int param_1)

{
  int iVar1;
  
  iVar1 = *(int_u *)(param_1 + (*(byte *)(param_1 + 4) + 0x44) * 4 + 4);
  if (iVar1 == 0) {
    *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 4;
    return;
  }
  DAT_0048aec4 = iVar1;
  *(int_u *)(iVar1 + 0xc) = param_1;
  *(bool *)(iVar1 + 4) = *(char *)(iVar1 + 5) != '\0';
  *(uint *)(iVar1 + 8) = *(uint *)(iVar1 + 8) | 0x11;
  return;
}


