/* 0042706c enter_offline_mode */

void enter_offline_mode(void)

{
  int iVar1;
  undefined4 uVar2;
  short_u *psVar3;
  
  iVar1 = RobotState_GetArea();
  if (iVar1 == 1) {
    return;
  }
  iVar1 = WIFI_GetSetupSsidType();
  if (iVar1 != 0) {
    WIFI_ConnToSsidType(0);
  }
  uVar2 = sysparam_get_robottype();
  RobotCfgTab_Load(uVar2);
  uVar2 = RobotCfgTab_GetModuleNum();
  RobotState_ModuleInUseUpdate(uVar2);
  psVar3 = (short_u *)RobotCfgTab_GetHealthCalc();
  GameState_SetCurHP((int)*psVar3);
  iVar1 = RobotCfgTab_GetHealthCalc();
  GameState_SetMaxHP((int)*(short_u *)(iVar1 + 2));
  iVar1 = RobotCfgTab_GetHeatLimit(0);
  uVar2 = __floatunsisf(*(undefined2 *)(iVar1 + 0x11));
  GameState_SetShootHeatCD(0,uVar2);
  iVar1 = RobotCfgTab_GetHeatLimit(1);
  uVar2 = __floatunsisf(*(undefined2 *)(iVar1 + 0x11));
  GameState_SetShootHeatCD(1,uVar2);
  GameState_SetLevel(1);
  RobotState_SetArea(0);
  FUN_004261f0(1);
  return;
}


