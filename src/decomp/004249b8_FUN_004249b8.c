/* 004249b8 light_manager_flash_yellow_ch0 (was FUN_004249b8) */
void light_manager_flash_yellow_ch0(void) __asm__("FUN_004249b8");
void light_manager_flash_yellow_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_00424a00;
  light_manager_send_solid_cmd_0x1154(1,LIGHT_YELLOW);
LAB_00424a00:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


