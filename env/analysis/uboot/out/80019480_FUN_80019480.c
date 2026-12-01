/* 80019480 FUN_80019480 */

undefined4 FUN_80019480(undefined4 *param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  FUN_8001890c();
  *(undefined4 *)(param_1[2] + 0xc) = param_2;
  *(undefined4 *)(param_1[2] + 0x10) = param_1[3];
  uVar1 = FUN_80019430();
  *(undefined4 *)(param_1[2] + 8) = uVar1;
  param_1[2] = uVar1;
  *param_1 = 0;
  FUN_8001890c(param_1);
  return 0;
}


