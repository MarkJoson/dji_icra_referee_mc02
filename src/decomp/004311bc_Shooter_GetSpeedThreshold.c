/* 004311bc Shooter_GetSpeedThreshold */

undefined4 Shooter_GetSpeedThreshold(uint param_1)

{
  return *(undefined4 *)(&DAT_00492250 + (param_1 & 0xff) * 0x24);
}


