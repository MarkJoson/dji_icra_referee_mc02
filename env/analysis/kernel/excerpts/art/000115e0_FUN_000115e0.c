/* 000115e0 FUN_000115e0 */

void FUN_000115e0(undefined4 *param_1)

{
  int iVar1;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  param_1[7] = 0;
  param_1[8] = 0;
  param_1[9] = 0xffffffff;
  memset(param_1 + 10,0,0x10);
  memset(param_1 + 0xe,0,0x10);
  iVar1 = 6;
  do {
    iVar1 = iVar1 + -1;
    param_1[0x12] = 0;
    param_1[0x18] = 0;
    param_1[0x1e] = 0;
    param_1 = param_1 + 1;
  } while (iVar1 != 0);
  return;
}


