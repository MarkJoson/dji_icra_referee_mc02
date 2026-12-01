/* 9f000668 FUN_9f000668 */

int FUN_9f000668(uint param_1)

{
  int iVar1;
  
  iVar1 = *(int *)(PTR_DAT_9f002fc0 + 0x3048);
  if (param_1 < (uint)(*(int *)(PTR_DAT_9f002fc0 + 0x3044) - iVar1)) {
    *(uint *)(PTR_DAT_9f002fc0 + 0x3048) = param_1 + iVar1;
    return iVar1;
  }
  return 0;
}


