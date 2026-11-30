/* 004237cc light_manager_blink_find_robot_ch1 (was FUN_004237cc) */
void light_manager_blink_find_robot_ch1(void) __asm__("FUN_004237cc");
void light_manager_blink_find_robot_ch1(void)

{
  if (g_light_fx_tick_a == 0) {
    light_manager_send_reset_cmd_0x1162(2);
  }
  else if (2 < g_light_fx_tick_a) goto LAB_0042383c;
  light_manager_send_blink_cmd_0x1158(2,LIGHT_GREEN,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_0042383c:
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}


