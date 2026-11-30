/* 00440b30 FUN_00440b30 */

void FUN_00440b30(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  byte *pbVar5;
  
  param_3 = param_3 + param_1 * 0x10;
  iVar1 = 0;
  iVar4 = param_3;
  do {
    iVar2 = 0;
    do {
      pbVar3 = (byte *)(param_2 + iVar1 + iVar2);
      pbVar5 = (byte *)(iVar4 + iVar2);
      iVar2 = iVar2 + 1;
      *pbVar3 = *pbVar5 ^ *pbVar3;
    } while (iVar2 != 4);
    iVar1 = iVar1 + 4;
    iVar4 = iVar1 + param_3;
  } while (iVar1 != 0x10);
  return;
}


