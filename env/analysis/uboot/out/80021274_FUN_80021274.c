/* 80021274 FUN_80021274 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_80021274(void)

{
  uint uVar1;
  
  FUN_80020b6c();
  _DAT_bf000000 = 1;
  FUN_80020b04(0x9f000000,0x20,1);
  uVar1 = _DAT_bf000018;
  FUN_80020af0();
  return uVar1 & 0xffffff;
}


