/* 00431170 Shooter_GetHeatThreshold */

int Shooter_GetHeatThreshold(uint shooter_id)

{
  return (int)*(short_u *)(&g_shooter_heat_threshold_tab + (shooter_id & 0xff) * 0x24);
}


