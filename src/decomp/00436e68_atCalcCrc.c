/* 00436e68 atCalcCrc */

void atCalcCrc(int param_1)

{
  uint uVar1;
  
  uVar1 = *(byte *)(param_1 + 1) - 2 & 0xff;
  atCRC(uVar1,param_1 + 1,param_1 + 1 + uVar1);
  return;
}


