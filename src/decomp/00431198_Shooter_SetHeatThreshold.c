/* 00431198 Shooter_SetHeatThreshold */

void Shooter_SetHeatThreshold(uint shooter_id,undefined2 threshold)

{
  *(undefined2 *)(&g_shooter_heat_threshold_tab + (shooter_id & 0xff) * 0x24) = threshold;
  return;
}


