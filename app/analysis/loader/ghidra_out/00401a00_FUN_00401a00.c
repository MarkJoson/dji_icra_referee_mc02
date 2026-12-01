/* 00401a00 FUN_00401a00 */

void FUN_00401a00(byte *param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  byte *pbVar4;
  
  if ((param_1 != (byte *)0x0) && (2 < param_2)) {
    pbVar4 = param_1 + (param_2 - 1);
    uVar2 = 0x77;
    do {
      bVar1 = *param_1;
      param_1 = param_1 + 1;
      uVar3 = uVar2 ^ bVar1;
      uVar2 = (uint)(byte)PTR_DAT_00401a20[uVar3];
    } while (pbVar4 != param_1);
    *pbVar4 = PTR_DAT_00401a20[uVar3];
  }
  return;
}


