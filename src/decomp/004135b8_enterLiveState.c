/* 004135b8 enterLiveState */

void enterLiveState(void)

{
  int iVar1;
  
  iVar1 = RobotState_GetWorkMode();
  if (iVar1 == 1) {
    power_mgr_config(0,2);
    power_mgr_config(1,2);
    power_mgr_config(2,2);
    return;
  }
  return;
}


