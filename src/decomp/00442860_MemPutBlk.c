/* 00442860 MemPutBlk */

undefined4 MemPutBlk(undefined4 *param_1,undefined4 *param_2)

{
  if (param_2 == (undefined4 *)0x0) {
    return 0xffffffff;
  }
  *param_2 = *param_1;
  *param_1 = param_2;
  *(short_u *)(param_1 + 1) = *(short_u *)(param_1 + 1) + 1;
  return 0;
}


