/* 00430b30 Shooter_CalcInit */

void Shooter_CalcInit(uint param_1,undefined2 *param_2,undefined4 *param_3,undefined4 *param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined2 uVar5;
  
  iVar1 = (param_1 & 0xff) * 0x24;
  *(undefined4 *)(&DAT_0049224c + iVar1) = 0;
  *(undefined4 *)(&DAT_00492240 + iVar1) = 0;
  (&DAT_00492244)[iVar1] = *(undefined1 *)(param_2 + 8);
  *(undefined2 *)(&DAT_00492246 + iVar1) = *(undefined2 *)((int)param_2 + 0x11);
  *(undefined2 *)(&DAT_00492248 + iVar1) = *param_2;
  *(undefined4 *)(&DAT_00492250 + iVar1) = *param_3;
  iVar4 = 0;
  do {
    iVar3 = iVar4 + 6;
    iVar2 = iVar4 + iVar1;
    iVar4 = iVar4 + 1;
    (&DAT_00492254)[iVar2] = *(undefined1 *)((int)param_3 + iVar3);
  } while (iVar4 != 6);
  iVar1 = (param_1 & 0xff) * 0x24;
  uVar5 = __fixsfsi(*param_4);
  *(undefined2 *)(&DAT_0049225a + iVar1) = uVar5;
  iVar4 = 0;
  do {
    iVar3 = iVar4 + 6;
    iVar2 = iVar4 + iVar1;
    iVar4 = iVar4 + 1;
    (&DAT_0049225c)[iVar2] = *(undefined1 *)((int)param_4 + iVar3);
  } while (iVar4 != 6);
  return;
}


