/* 00426c08 mon_game_start_cb (was FUN_00426c08) */
void mon_game_start_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426c08");
void mon_game_start_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: area holds RobotState_GetArea(); event_msg is the game-start message. */
  int area;
  
  if ((*(char *)(event_msg + 0x20) != '\0') && (g_kick_out_mode_active == '\0')) {
    g_kick_out_mode_active = '\x01';
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
    prepare_work_mode(1);
  }
  area = RobotState_GetArea();
  if ((((area == 1) && ((*(byte *)(event_msg + 9) & 0xe0) == 0x20)) &&
      (*(char *)(event_msg + 0x21) == '\x03')) &&
     (g_module_mon_event_count = g_module_mon_event_count + 1, g_module_mon_event_count == 0x32)) {
    module_mon_send_kick_out_state(1);
    g_module_mon_event_count = 0;
  }
  return;
}


