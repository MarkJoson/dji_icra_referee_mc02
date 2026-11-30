/* 004311e4 Shooter_SetSpeedThreshold */

void Shooter_SetSpeedThreshold(uint param_1,undefined4 param_2)

{
  *(undefined4 *)(&DAT_00492250 + (param_1 & 0xff) * 0x24) = param_2;
  return;
}


