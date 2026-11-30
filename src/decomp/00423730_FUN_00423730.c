/* 00423730 light_manager_blink_find_robot_ch0 (was FUN_00423730) */
void light_manager_blink_find_robot_ch0(void) __asm__("FUN_00423730");
void light_manager_blink_find_robot_ch0(void)

{
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else if (2 < g_light_fx_tick_main) goto LAB_004237a0;
  light_manager_send_blink_cmd_0x1158(1,LIGHT_GREEN,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_004237a0:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


