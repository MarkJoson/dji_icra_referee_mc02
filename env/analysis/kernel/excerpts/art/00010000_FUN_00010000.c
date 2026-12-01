/* 00010000 FUN_00010000 */

int FUN_00010000(undefined4 param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  while( true ) {
    if (param_4 <= iVar3) {
      return 0;
    }
    uVar1 = (uint)DAT_00013634;
    if (param_4 - iVar3 <= (int)(uint)DAT_00013634) {
      uVar1 = param_4 - iVar3;
    }
    iVar2 = (*DAT_00013674)(param_1,param_2 + iVar3,param_3 + iVar3,uVar1);
    if (iVar2 != 0) break;
    iVar3 = iVar3 + (uint)DAT_00013634;
  }
  return iVar2;
}


