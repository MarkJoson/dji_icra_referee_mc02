/* 80020b04 FUN_80020b04 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80020b04(undefined4 param_1,uint param_2,int param_3)

{
  uint uVar1;
  
  _DAT_bf000010 = param_1;
  uVar1 = 0x80000000;
  if (param_3 != 0) {
    uVar1 = 0x84000000;
  }
  _DAT_bf000014 = param_2 | *(uint *)(DAT_8002abb4 + -0x5eb0) | uVar1;
  return;
}


