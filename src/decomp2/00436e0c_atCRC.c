/* 00436e0c atCRC */

void atCRC(int param_1,byte *param_2,undefined1 *param_3)

{
  uint uVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  
  pbVar3 = param_2 + param_1;
  uVar1 = 0;
  for (; iVar4 = 8, param_2 != pbVar3; param_2 = param_2 + 1) {
    bVar2 = 1;
    do {
      uVar5 = uVar1 >> 0xf;
      uVar1 = (uVar1 & 0x7fff) << 1;
      if (((bVar2 & *param_2) != 0) != uVar5) {
        uVar1 = uVar1 ^ 0x8005;
      }
      iVar4 = iVar4 + -1;
      bVar2 = bVar2 << 1;
    } while (iVar4 != 0);
  }
  *param_3 = (char)uVar1;
  param_3[1] = (char)(uVar1 >> 8);
  return;
}


