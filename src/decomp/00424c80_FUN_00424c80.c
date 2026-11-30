/* 00424c80 light_manager_flash_timed_white_ch0 (was FUN_00424c80) */
void light_manager_flash_timed_white_ch0(void) __asm__("FUN_00424c80");
void light_manager_flash_timed_white_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,LIGHT_WHITE);
  }
  else if (7 < g_light_fx_tick_main) {
    g_light_effect_mask = g_light_effect_mask & 0xfffeffff;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


