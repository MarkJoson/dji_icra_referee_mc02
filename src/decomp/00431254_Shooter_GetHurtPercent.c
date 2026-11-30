/* 00431254 Shooter_GetHurtPercent */

undefined4 Shooter_GetHurtPercent(uint shooter_id)

{
  undefined4 hurt_percent;
  
  hurt_percent = *(undefined4 *)(&g_shooter_hurt_tab + (shooter_id & 0xff) * 0x24);
  *(undefined4 *)(&g_shooter_hurt_tab + (shooter_id & 0xff) * 0x24) = 0;
  return hurt_percent;
}


