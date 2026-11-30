/* 00440500 FUN_00440500 */

void FUN_00440500(uint *param_1,uint *param_2,uint *param_3)

{
  uint uVar1;
  
  uVar1 = *param_2;
  *param_1 = (uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8) ^
             *param_3;
  uVar1 = param_2[1];
  param_1[1] = (uVar1 << 0x18 | uVar1 >> 0x18 | (uVar1 & 0xff0000) >> 8 | (uVar1 & 0xff00) << 8) ^
               param_3[1];
  return;
}


