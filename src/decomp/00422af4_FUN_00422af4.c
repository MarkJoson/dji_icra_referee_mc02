/* 00422af4 light_manager_send_reset_cmd_0x1162 (was FUN_00422af4) */
/* file-local light command constant */
#define k_cmd_light_reset_0x1162 0x1162 /* per-channel reset command id */

void light_manager_send_reset_cmd_0x1162(undefined1 channel) __asm__("FUN_00422af4");
void light_manager_send_reset_cmd_0x1162(undefined1 channel)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define channel_payload (*( undefined1 (*)[12] )( __frame + 0 ))
  channel_payload[0] = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_reset_0x1162,channel_payload,1);
  return;
}


