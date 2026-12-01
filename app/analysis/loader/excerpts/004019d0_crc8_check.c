/* 004019d0 FUN_004019d0 */

bool FUN_004019d0(byte *param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  
  if ((param_1 == (byte *)0x0) || (param_2 < 3)) {
    return false;
  }
  pbVar4 = param_1 + (param_2 - 1);
  uVar2 = 0x77;
  do {
    bVar1 = *param_1;
    param_1 = param_1 + 1;
    uVar3 = uVar2 ^ bVar1;
    uVar2 = (uint)(byte)PTR_DAT_004019fc[uVar3];
  } while (pbVar4 != param_1);
  return PTR_DAT_004019fc[uVar3] == *pbVar4;
}


