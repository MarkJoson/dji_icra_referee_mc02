/* 004121a0 module_state_poll_thread (was FUN_004121a0) */
void module_state_poll_thread(void) __asm__("FUN_004121a0");
void module_state_poll_thread(void)

{
  short tick_countdown;
  undefined1 sendcfg_req_buf [24]; /* sendcfg packet scratch */
  undefined1 cmd1500_payload [8]; /* payload for cmd 0x1500 */
  
  tick_countdown = 2;
  do {
    if (tick_countdown == 0) {
      cmd1500_payload[0] = 0;
      tick_countdown = 2;
      protocol_sendcfg_receiver(sendcfg_req_buf,0xff,7,0x1f);
      protocol_send_v0(sendcfg_req_buf,0x1500,cmd1500_payload,1);
    }
    else {
      tick_countdown = tick_countdown + -1;
    }
    sleepms(100);
  } while( true );
}


