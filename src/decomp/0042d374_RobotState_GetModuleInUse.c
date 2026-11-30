/* 0042d374 RobotState_GetModuleInUse */

uint RobotState_GetModuleInUse(undefined4 param_1)

{
  uint extraout_v1;
  
  __ashldi3(0,1,param_1);
  return extraout_v1 & (byte)DAT_00491e34;
}


