/* 00427df0 leave_kick_out_mode */

void leave_kick_out_mode(void)

{
  FUN_00425ca0(1);
  if (kick_out_mode_stach != '\x01') {
    event_subscribe(&DAT_0049168c,0x1600,0x19,1,FUN_00426cd4);
    DAT_00491681 = 0;
    event_subscribe(&DAT_0049168c,0x20000003,4,1,FUN_00427b7c);
  }
  prepare_work_mode(kick_out_mode_stach);
  return;
}


