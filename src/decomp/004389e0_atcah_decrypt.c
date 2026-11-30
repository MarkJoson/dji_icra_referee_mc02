/* 004389e0 atcah_decrypt */

undefined4 atcah_decrypt(int_u *param_1)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  
  if ((*param_1 == 0) || (iVar1 = param_1[1], iVar1 == 0)) {
    return 0xe2;
  }
  if ((*(uint *)(iVar1 + 0x20) & 0xd800000) != 0x4800000) {
    *(ushort *)(iVar1 + 0x20) = *(ushort *)(iVar1 + 0x20) & 0xff7f;
    return 0xf4;
  }
  iVar1 = 0;
  do {
    pbVar2 = (byte *)(*param_1 + iVar1);
    pbVar3 = (byte *)(param_1[1] + iVar1);
    iVar1 = iVar1 + 1;
    *pbVar2 = *pbVar2 ^ *pbVar3;
  } while (iVar1 != 0x20);
  *(ushort *)(param_1[1] + 0x20) = *(ushort *)(param_1[1] + 0x20) & 0xff7f;
  return 0;
}


