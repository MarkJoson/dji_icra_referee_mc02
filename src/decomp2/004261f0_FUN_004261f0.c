/* 004261f0 FUN_004261f0 */

void FUN_004261f0(undefined4 param_1)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  undefined4 uVar4;
  int iVar5;
  
  iVar1 = GameState_GetCurHP();
  if (0 < iVar1) {
    enterLiveState();
  }
  RobotState_SetWorkMode(param_1);
  uVar2 = RobotCfgTab_GetPowerLimit();
  power_mgr_calc_init(uVar2);
  iVar1 = 0;
  do {
    uVar2 = RobotCfgTab_GetHeatLimit(iVar1);
    uVar3 = RobotCfgTab_GetSpeedLimit(iVar1);
    uVar4 = RobotCfgTab_GetFreqLimit(iVar1);
    Shooter_CalcInit(iVar1,uVar2,uVar3,uVar4);
    uVar2 = Shooter_GetHeatThreshold(iVar1);
    uVar2 = __floatsisf(uVar2);
    iVar5 = iVar1 + 1;
    GameState_SetShootHeatThreshold(iVar1,uVar2);
    iVar1 = iVar5;
  } while (iVar5 != 3);
  FUN_0042614c(0xff,7,0x1f);
  return;
}


