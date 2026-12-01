/* 80023e00 FUN_80023e00 */

ulonglong FUN_80023e00(int param_1,uint param_2,uint param_3)

{
  uint uVar1;
  
  if (param_3 == 0) {
    return CONCAT44(param_2,param_1);
  }
  uVar1 = 0x20 - param_3;
  if ((int)uVar1 < 1) {
    return (ulonglong)(param_2 << (-uVar1 & 0x1f));
  }
  return CONCAT44(param_2 << (param_3 & 0x1f),
                  param_2 >> (uVar1 & 0x1f) | param_1 << (param_3 & 0x1f));
}


