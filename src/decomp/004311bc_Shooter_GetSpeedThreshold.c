/* 004311bc Shooter_GetSpeedThreshold */

undefined4 Shooter_GetSpeedThreshold(uint shooter_id)

{
  return *(undefined4 *)(&g_shooter_speed_threshold_tab + (shooter_id & 0xff) * 0x24);
}


