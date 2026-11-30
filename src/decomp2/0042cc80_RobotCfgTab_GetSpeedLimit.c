/* 0042cc80 RobotCfgTab_GetSpeedLimit */

int RobotCfgTab_GetSpeedLimit(uint param_1)

{
  return (param_1 & 0xff) * 0x12 + 0x1897d46;
}


