/* 00401a54 FUN_00401a54 */

bool FUN_00401a54(byte *param_1,uint param_2)

{
  byte *pbVar1;
  uint uVar2;
  uint uVar3;
  
  if ((param_1 == (byte *)0x0) || (param_2 < 3)) {
    return false;
  }
  uVar2 = 0x1862;
  pbVar1 = param_1;
  do {
    uVar3 = uVar2 ^ *pbVar1;
    pbVar1 = pbVar1 + 1;
    uVar2 = (uint)*(ushort *)(PTR_DAT_00401aa4 + (uVar3 & 0xff) * 2) ^ uVar2 >> 8;
  } while (param_1 + (param_2 - 2) != pbVar1);
  if ((uint)param_1[param_2 - 2] == (uVar2 & 0xff)) {
    return (ushort)param_1[param_2 - 1] == *(ushort *)(PTR_DAT_00401aa4 + (uVar3 & 0xff) * 2) >> 8;
  }
  return false;
}


