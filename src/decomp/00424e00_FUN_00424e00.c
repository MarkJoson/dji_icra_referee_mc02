/* 00424e00 light_manager_flash_dark_ch0 (was FUN_00424e00) */
void light_manager_flash_dark_ch0(void) __asm__("FUN_00424e00");
void light_manager_flash_dark_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_00424e64;
  light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424e64:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


