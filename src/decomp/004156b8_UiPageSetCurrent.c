/* 004156b8 UiPageSetCurrent */

void UiPageSetCurrent(int param_1)

{
  int iVar1;
  
  iVar1 = param_1;
  *(int_u *)(param_1 + 0xc) = DAT_0048aec4;
  DAT_0048aec4 = iVar1;
  *(bool *)(param_1 + 4) = *(char *)(param_1 + 5) != '\0';
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  return;
}


