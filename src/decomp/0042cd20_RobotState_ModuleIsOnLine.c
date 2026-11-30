/* 0042cd20 RobotState_ModuleIsOnLine */

uint RobotState_ModuleIsOnLine(undefined1 param_1)

{
  uint extraout_v1;
  
  __lshrdi3(DAT_00491e20,DAT_00491e24,param_1);
  return extraout_v1 & 1;
}


