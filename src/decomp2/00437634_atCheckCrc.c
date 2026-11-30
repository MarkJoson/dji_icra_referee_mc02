/* 00437634 atCheckCrc */

byte atCheckCrc(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  byte local_18;
  byte local_17;
  
  bVar1 = 0xe2;
  if (1 < *param_1) {
    uVar2 = (uint)(byte)(*param_1 - 2);
    atCRC(uVar2,param_1,&local_18);
    bVar1 = 0xe5;
    if (local_18 == param_1[uVar2]) {
      bVar1 = -(local_17 != (param_1 + uVar2)[1]) & 0xe5;
    }
  }
  return bVar1;
}


