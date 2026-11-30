/* 0042f020 atsha204a_lock_config_zone_handle */

void atsha204a_lock_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define result_buf (*( undefined1 (*)[8] )( __frame + 0 ))
  result_buf[0] = 0;
  oled_disable();
  result_buf[0] = atsha204a_lock_config_zone();
  oled_enable();
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140c,result_buf,1);
  return;
}


