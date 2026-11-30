/* 00423c88 light_manager_blink_white_ch1 (was FUN_00423c88) */
void light_manager_blink_white_ch1(void) __asm__("FUN_00423c88");
void light_manager_blink_white_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
    light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (g_light_fx_tick_a < 3) {
    light_manager_send_blink_cmd_0x1158(2,LIGHT_WHITE,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,200)
    ;
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}


