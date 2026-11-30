/* 0042cc5c RobotCfgTab_GetHeatLimit */

int RobotCfgTab_GetHeatLimit(uint param_1)

{
  return (param_1 & 0xff) * 0x13 + 0x1897d7c;
}


