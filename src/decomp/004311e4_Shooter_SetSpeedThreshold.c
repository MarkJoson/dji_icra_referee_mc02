/* 004311e4 Shooter_SetSpeedThreshold */

void Shooter_SetSpeedThreshold(uint shooter_id,undefined4 threshold)

{
  *(undefined4 *)(&g_shooter_speed_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}


