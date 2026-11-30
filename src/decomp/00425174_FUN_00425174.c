/* 00425174 light_manager_show_idle_level_ch0 (was FUN_00425174) */
void light_manager_show_idle_level_ch0(void) __asm__("FUN_00425174");
void light_manager_show_idle_level_ch0(void)

{
  /* wave 2: work_mode holds RobotState_GetWorkMode(). */
  int work_mode;
  
  work_mode = RobotState_GetWorkMode();
  if (work_mode == 0) {
    if (g_light_fx_tick_main == 0) {
      light_manager_send_reset_cmd_0x1162(1);
    }
    else if (g_light_fx_tick_main < 0x1e) {
      light_manager_send_bar_level_cmd_0x1156(g_light_active_color,(g_light_fx_tick_main & 0x7f) << 1);
    }
    g_light_fx_tick_main = g_light_fx_tick_main + 1;
    if (g_light_fx_tick_main == 0xffffffff) {
      g_light_fx_tick_main = 0x1e;
    }
  }
  return;
}


