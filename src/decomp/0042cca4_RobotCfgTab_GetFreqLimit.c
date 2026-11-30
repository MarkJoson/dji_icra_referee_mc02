/* 0042cca4 RobotCfgTab_GetFreqLimit */

int RobotCfgTab_GetFreqLimit(uint param_1)

{
  return (param_1 & 0xff) * 0x12 + 0x1897db5;
}


