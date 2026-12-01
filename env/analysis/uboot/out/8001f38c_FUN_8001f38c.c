/* 8001f38c FUN_8001f38c */

void FUN_8001f38c(char param_1,byte param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  byte bVar5;
  
  if ((-1 < param_1) && (iVar2 = (int)(char)param_2 >> 3, param_2 < 0x40)) {
    uVar4 = (int)(char)param_2 & 7;
    iVar3 = param_1 * 8;
    if (param_3 == 1) {
      pbVar1 = (byte *)(DAT_8002abb4 + -0x4350 + iVar3 + iVar2);
      bVar5 = (byte)(1 << uVar4) | *pbVar1;
    }
    else {
      pbVar1 = (byte *)(DAT_8002abb4 + -0x4350 + iVar3 + iVar2);
      bVar5 = (byte)(1 << uVar4);
      if (param_3 == 2) {
        bVar5 = bVar5 ^ *pbVar1;
      }
      else {
        bVar5 = ~bVar5 & *pbVar1;
      }
    }
    *pbVar1 = bVar5;
  }
  return;
}


