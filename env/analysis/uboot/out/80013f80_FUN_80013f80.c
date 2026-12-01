/* 80013f80 FUN_80013f80 */

int FUN_80013f80(byte *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  
  pbVar4 = (byte *)(DAT_8002abbc + 0x7e9c);
  bVar1 = *param_1;
  do {
    uVar3 = (uint)bVar1;
    uVar2 = (uint)*pbVar4;
    param_1 = param_1 + 1;
    pbVar4 = pbVar4 + 1;
    if (uVar2 != uVar3) goto LAB_80013fb4;
    bVar1 = *param_1;
  } while (uVar3 != 0);
  uVar3 = uVar2;
LAB_80013fb4:
  return uVar3 - uVar2;
}


