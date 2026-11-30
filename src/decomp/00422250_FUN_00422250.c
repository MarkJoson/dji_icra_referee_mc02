/* 00422250 light_manager_shooter_heat_timer2_cb (was FUN_00422250) */
void light_manager_shooter_heat_timer2_cb(void) __asm__("FUN_00422250");
void light_manager_shooter_heat_timer2_cb(void)

{
  g_light_shooter_fx_mask = g_light_shooter_fx_mask & 0xffdf;
  return;
}


