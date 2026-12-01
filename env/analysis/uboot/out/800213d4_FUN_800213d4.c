/* 800213d4 FUN_800213d4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_800213d4(void)

{
  uint uVar1;
  
  uVar1 = (_DAT_b8000000 & 0x3fffffff) >> 0x1b;
  if ((int)_DAT_b8000000 < 0) {
    uVar1 = uVar1 + 8;
  }
  return uVar1 >> 1;
}


