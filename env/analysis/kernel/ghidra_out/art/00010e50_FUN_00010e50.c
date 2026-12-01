/* 00010e50 FUN_00010e50 */

int FUN_00010e50(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = _29(*(uint *)(param_1 + 0x24) >> 0x14,*(uint *)(param_1 + 0x24) & 0xf);
  if (-1 < iVar1) {
    *(int *)(param_2 + 0x70) = iVar1;
    iVar1 = 0;
  }
  return iVar1;
}


