/* LAB_00422250 */

void light_manager_shooter_heat_timer2_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
  return;
}


