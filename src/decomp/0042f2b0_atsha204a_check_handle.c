/* 0042f2b0 atsha204a_check_handle */

void atsha204a_check_handle(undefined4 cmd_ctx,int req_payload)

{
  int watchdog_status;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define result_buf (*( undefined1 (*)[8] )( __frame + 0 ))
  result_buf[0] = 1;
  watchdog_status = atsha204a_watchdog();
  if (watchdog_status == 0) {
    result_buf[0] = 0;
  }
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140f,result_buf,1);
  return;
}


