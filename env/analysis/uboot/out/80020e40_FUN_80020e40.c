/* 80020e40 FUN_80020e40 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80020e40(undefined4 param_1,uint param_2,int param_3,int param_4)

{
  uint uVar1;
  
  FUN_80020b6c();
  _DAT_bf000000 = 1;
  FUN_80020b48();
  FUN_80020b04(param_2 & 0xffffff | 0x2000000,0x20,0);
  for (uVar1 = 0; uVar1 < param_3 - 1U; uVar1 = uVar1 + 1) {
    FUN_80020b04(*(undefined1 *)(param_4 + uVar1),8,0);
  }
  FUN_80020b04(*(undefined1 *)(param_4 + (param_3 - 1U)),8,1);
  FUN_80020bb0();
  FUN_80020af0();
  return;
}


