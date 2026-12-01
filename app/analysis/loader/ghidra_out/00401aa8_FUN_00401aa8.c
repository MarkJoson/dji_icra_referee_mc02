/* 00401aa8 FUN_00401aa8 */

void FUN_00401aa8(byte *param_1,uint param_2)

{
  byte bVar1;
  ushort uVar2;
  byte *pbVar3;
  uint uVar4;
  
  if ((param_1 != (byte *)0x0) && (2 < param_2)) {
    uVar4 = 0x1862;
    pbVar3 = param_1;
    do {
      bVar1 = *pbVar3;
      pbVar3 = pbVar3 + 1;
      uVar2 = *(ushort *)(PTR_DAT_00401ae0 + ((uVar4 ^ bVar1) & 0xff) * 2);
      uVar4 = (uint)uVar2 ^ uVar4 >> 8;
    } while (param_1 + (param_2 - 2) != pbVar3);
    param_1[param_2 - 2] = (byte)uVar4;
    param_1[param_2 - 1] = (byte)(uVar2 >> 8);
  }
  return;
}


