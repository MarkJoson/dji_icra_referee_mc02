/* 0042af94 FUN_0042af94 */

void FUN_0042af94(int param_1,int param_2)

{
  short sVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar3 = (param_2 - param_1) + -1;
  if (iVar3 < 1) {
    if (iVar3 < -1) {
      DAT_00491b61 = DAT_00491b61 - 1;
      return;
    }
  }
  else {
    iVar2 = 0;
    uVar4 = (uint)DAT_00491b61;
    do {
      sVar1 = (short)iVar2;
      iVar2 = iVar2 + 1;
      *(short_u *)(&DAT_00491b5a + ((uVar4 & 0xff) + 4) * 2) = sVar1 + (short)param_1 + 1;
      uVar4 = (uint)DAT_00491b61 + iVar2;
    } while (iVar2 < iVar3);
    DAT_00491b61 = ((char)(param_2 - param_1) + DAT_00491b61) - 1;
  }
  return;
}


