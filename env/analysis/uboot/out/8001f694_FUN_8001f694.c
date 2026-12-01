/* 8001f694 FUN_8001f694 */

void FUN_8001f694(char param_1,byte param_2,int param_3)

{
  uint uVar1;
  
  for (uVar1 = 0; *(char *)(param_3 + uVar1) != '\0'; uVar1 = uVar1 + 1 & 0xff) {
    FUN_8001f44c(param_1,param_2);
    param_2 = param_2 + 1;
    if (0x14 < param_2) {
      param_1 = param_1 + '\x01';
      param_2 = 0;
    }
  }
  return;
}


