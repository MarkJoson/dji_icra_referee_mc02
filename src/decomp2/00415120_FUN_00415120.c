/* 00415120 FUN_00415120 */

undefined4 FUN_00415120(uint *param_1,uint param_2)

{
  uint uVar1;
  
  if ((param_1 == (uint *)0x0) || (uVar1 = *param_1, 0x30 < uVar1)) {
    return 0;
  }
  *param_1 = uVar1 + 1;
  param_1[uVar1 + 2] = param_2;
  return 1;
}


