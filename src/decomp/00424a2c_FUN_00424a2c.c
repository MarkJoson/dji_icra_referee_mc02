/* 00424a2c light_manager_flash_yellow_ch1 (was FUN_00424a2c) */
void light_manager_flash_yellow_ch1(void) __asm__("FUN_00424a2c");
void light_manager_flash_yellow_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424a74;
  light_manager_send_solid_cmd_0x1154(2,LIGHT_YELLOW);
LAB_00424a74:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}


