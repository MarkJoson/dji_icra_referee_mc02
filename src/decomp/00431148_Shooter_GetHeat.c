/* 00431148 Shooter_GetHeat */

undefined4 Shooter_GetHeat(uint shooter_id)

{
  return *(undefined4 *)(&g_shooter_heat_tab + (shooter_id & 0xff) * 0x24);
}


