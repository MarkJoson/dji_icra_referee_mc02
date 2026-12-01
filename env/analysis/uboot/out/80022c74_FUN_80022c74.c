/* 80022c74 FUN_80022c74 */

int FUN_80022c74(byte *param_1,undefined4 *param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  
  if (*param_1 == 0x30) {
    pbVar3 = param_1 + 1;
    if ((param_1[1] == 0x78) && ((PTR_DAT_8002ada4[param_1[2]] & 0x44) != 0)) {
      pbVar3 = param_1 + 2;
      param_3 = 0x10;
    }
    else if (param_3 == 0) {
      param_3 = 8;
    }
    param_1 = pbVar3;
  }
  else if (param_3 == 0) {
    param_3 = 10;
  }
  iVar4 = 0;
  while( true ) {
    bVar1 = *param_1;
    bVar2 = PTR_DAT_8002ada4[bVar1];
    if ((bVar2 & 0x44) == 0) break;
    if ((bVar2 & 4) == 0) {
      uVar5 = (int)(char)bVar1 - 0x37;
      if ((bVar2 & 2) != 0) {
        uVar5 = (bVar1 - 0x20 & 0xff) - 0x37;
      }
    }
    else {
      uVar5 = (int)(char)bVar1 - 0x30;
    }
    if (param_3 <= uVar5) break;
    iVar4 = iVar4 * param_3 + uVar5;
    param_1 = param_1 + 1;
  }
  if (param_2 == (undefined4 *)0x0) {
    return iVar4;
  }
  *param_2 = param_1;
  return iVar4;
}


