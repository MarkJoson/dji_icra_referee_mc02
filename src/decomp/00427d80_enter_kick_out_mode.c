/* 00427d80 enter_kick_out_mode */

void enter_kick_out_mode(void)

{
  kick_out_mode_stach = RobotState_GetArea();
  FUN_00425ca0(3);
  if (kick_out_mode_stach != '\x01') {
    event_unsubscribe(&DAT_0049168c,0x1600);
    DAT_00491681 = 1;
    event_unsubscribe(&DAT_0049168c,0x20000003);
  }
  prepare_work_mode(8);
  return;
}


