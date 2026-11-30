/* 00413564 enterDeadState */

/* work_mode: mode that decides whether the power channels are disabled */

void enterDeadState(void)

{
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 1) {
    power_mgr_config(0,1);
    power_mgr_config(1,1);
    power_mgr_config(2,1);
    return;
  }
  return;
}


