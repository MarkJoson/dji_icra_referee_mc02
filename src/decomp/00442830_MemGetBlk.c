/* 00442830 MemGetBlk */

undefined4 * MemGetBlk(undefined4 *param_1)

{
  undefined4 *puVar1;
  undefined4 uVar2;
  
  if (*(short_u *)(param_1 + 1) == 0) {
    return (undefined4 *)0x0;
  }
  puVar1 = (undefined4 *)*param_1;
  uVar2 = *puVar1;
  *(short_u *)(param_1 + 1) = *(short_u *)(param_1 + 1) + -1;
  *param_1 = uVar2;
  return puVar1;
}


