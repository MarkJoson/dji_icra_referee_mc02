/* 00421e38 FUN_00421e38 */

void FUN_00421e38(undefined4 param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  byte bVar5;
  
  iVar1 = GameState_GetCurHP();
  if (iVar1 < 1) {
    return;
  }
  bVar5 = *(byte *)(param_2 + 0x17) & 3;
  if (bVar5 == 2) {
    iVar2 = RobotCfgTab_GetHealthCalc();
    uVar3 = (uint)*(byte *)(iVar2 + 7);
    uVar4 = (uint)*(byte *)(iVar2 + 6) << 8;
  }
  else if (bVar5 == 3) {
    iVar2 = RobotCfgTab_GetHealthCalc();
    uVar3 = (uint)*(byte *)(iVar2 + 9);
    uVar4 = (uint)*(byte *)(iVar2 + 8) << 8;
  }
  else {
    uVar3 = 0;
    if (bVar5 != 1) goto LAB_00421ec8;
    iVar2 = RobotCfgTab_GetHealthCalc();
    uVar3 = (uint)*(byte *)(iVar2 + 5);
    uVar4 = (uint)*(byte *)(iVar2 + 4) << 8;
  }
  uVar3 = uVar3 | uVar4;
LAB_00421ec8:
  GameState_SetCurHP(iVar1 - uVar3 & (int)~(iVar1 - uVar3) >> 0x1f);
  return;
}


