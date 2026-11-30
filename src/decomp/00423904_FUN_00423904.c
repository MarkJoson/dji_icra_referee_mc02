/* 00423904 light_manager_send_solid_cmd_0x1154 (was FUN_00423904) */
/* file-local light-solid constants */
#define k_light_pkt_header 0xfe /* first payload byte of the light commands */
#define k_light_solid_payload_len 7 /* solid-color command payload bytes */
#define k_cmd_light_solid_0x1154 0x1154 /* solid-color command id */

void light_manager_send_solid_cmd_0x1154(undefined1 channel,uint color_word) __asm__("FUN_00423904");
void light_manager_send_solid_cmd_0x1154(undefined1 channel,uint color_word)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[4452];
#define solid_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define solid_pkt_channel (*( undefined1 * )( __frame + 1 ))
#define solid_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define solid_pkt_color_be (*( uint * )( __frame + 3 ))

  solid_pkt_b0 = k_light_pkt_header;
  solid_pkt_b2 = 1;
  solid_pkt_color_be = (color_word & 0xff0000) >> 8 | (color_word >> 0x18) << 0x10 | (color_word >> 8) << 0x18;
  solid_pkt_channel = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_solid_0x1154,&solid_pkt_b0,k_light_solid_payload_len);
  return;
}


