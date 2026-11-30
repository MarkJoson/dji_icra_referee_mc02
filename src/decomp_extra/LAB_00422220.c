/* LAB_00422220 */

void light_manager_shooter_heat_timer0_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xfffd;
  return;
}


