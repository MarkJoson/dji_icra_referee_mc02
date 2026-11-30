/* 00427d80 enter_kick_out_mode */

void enter_kick_out_mode(void)

{
  kick_out_mode_stach = RobotState_GetArea();
  module_mon_send_kick_out_state(3);
  if (kick_out_mode_stach != '\x01') {
    event_unsubscribe(&g_module_mon_event_subscriber,0x1600);
    g_kick_out_mode_active = 1;
    event_unsubscribe(&g_module_mon_event_subscriber,0x20000003);
  }
  prepare_work_mode(8);
  return;
}


