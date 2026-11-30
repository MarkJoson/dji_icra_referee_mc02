/* 00427df0 leave_kick_out_mode */

void leave_kick_out_mode(void)

{
  module_mon_send_kick_out_state(1);
  if (kick_out_mode_stach != '\x01') {
    event_subscribe(&g_module_mon_event_subscriber,0x1600,0x19,1,mon_game_status_cb);
    g_kick_out_mode_active = 0;
    event_subscribe(&g_module_mon_event_subscriber,0x20000003,4,1,ir_cmd_cb);
  }
  prepare_work_mode(kick_out_mode_stach);
  return;
}


