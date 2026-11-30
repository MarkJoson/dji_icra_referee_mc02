/* 00430aec Power_GetHurtPercent */

undefined4 Power_GetHurtPercent(void)

{
  undefined4 hurt_percent;
  
  hurt_percent = g_power_mgr_hurt_percent;
  g_power_mgr_hurt_percent = 0;
  return hurt_percent;
}


