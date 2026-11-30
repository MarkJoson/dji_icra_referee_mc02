/* 00413564 enterDeadState */

void enterDeadState(void)

{
  int iVar1;
  
  iVar1 = RobotState_GetWorkMode();
  if (iVar1 == 1) {
    power_mgr_config(0,1);
    power_mgr_config(1,1);
    power_mgr_config(2,1);
    return;
  }
  return;
}


