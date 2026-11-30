/* 00424e90 light_manager_flash_dark_ch1 (was FUN_00424e90) */
void light_manager_flash_dark_ch1(void) __asm__("FUN_00424e90");
void light_manager_flash_dark_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_00424ef4;
  light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424ef4:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}


