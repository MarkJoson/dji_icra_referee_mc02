/* LAB_00422238 */

void light_manager_shooter_heat_timer1_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfff7;
  return;
}


