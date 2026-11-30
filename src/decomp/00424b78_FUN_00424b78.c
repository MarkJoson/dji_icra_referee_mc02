/* 00424b78 light_manager_flash_hit_white_ch0 (was FUN_00424b78) */
void light_manager_flash_hit_white_ch0(void) __asm__("FUN_00424b78");
void light_manager_flash_hit_white_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
  }
  else if (g_light_fx_tick_main < 3) {
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
    g_light_white_effect_timer = g_light_startup_flash_time;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


