/* 00010d9c _12 */

undefined4 _12(undefined4 param_1,int param_2,uint param_3,int param_4)

{
  undefined1 uVar1;
  uint uVar2;
  
  for (uVar2 = 0; uVar2 < param_3; uVar2 = uVar2 + 1 & 0xffff) {
    uVar1 = FUN_000100b0(param_1,uVar2 + param_2);
    *(undefined1 *)(param_4 + uVar2) = uVar1;
  }
  return 1;
}


