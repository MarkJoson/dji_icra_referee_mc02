/* 004135b8 enterLiveState */

/* work_mode: mode that decides whether the power channels are enabled */

void enterLiveState(void)

{
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 1) {
    power_mgr_config(0,2);
    power_mgr_config(1,2);
    power_mgr_config(2,2);
    return;
  }
  return;
}


