/* 004235ec light_manager_send_blink_cmd_0x1158 (was FUN_004235ec) */
/* file-local light-blink constants */
#define k_light_pkt_header 0xfe /* first payload byte of the light commands */
#define k_light_blink_duty 0x32 /* on/off duty constant in the blink payload */
#define k_light_blink_payload_len 0x12 /* blink command payload bytes */
#define k_cmd_light_blink_0x1158 0x1158 /* blink command id */

void light_manager_send_blink_cmd_0x1158(undefined1 channel,uint color_a,uint color_b,uint blink_period) __asm__("FUN_004235ec");
void light_manager_send_blink_cmd_0x1158(undefined1 channel,uint color_a,uint color_b,uint blink_period)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[65302];
#define blink_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define blink_pkt_channel (*( undefined1 * )( __frame + 1 ))
#define blink_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define blink_pkt_b3 (*( undefined1 * )( __frame + 3 ))
#define blink_pkt_b4 (*( undefined1 * )( __frame + 4 ))
#define blink_pkt_b5 (*( undefined1 * )( __frame + 5 ))
#define blink_pkt_color_a_be (*( uint * )( __frame + 6 ))
#define blink_pkt_color_b_be (*( uint * )( __frame + 10 ))
#define blink_pkt_period_be (*( uint * )( __frame + 14 ))

  blink_pkt_b0 = k_light_pkt_header;
  blink_pkt_b2 = 1;
  blink_pkt_b3 = 1;
  blink_pkt_b4 = k_light_blink_duty;
  blink_pkt_b5 = 0xff;
  blink_pkt_color_a_be = blink_period << 0x18 | blink_period >> 0x18 | (blink_period & 0xff0000) >> 8 | (blink_period & 0xff00) << 8
  ;
  blink_pkt_color_b_be = (color_a >> 0x10 & 0xff) << 8 | (color_a >> 0x18) << 0x10 | (color_a >> 8) << 0x18;
  blink_pkt_period_be = (color_b >> 0x10 & 0xff) << 8 | (color_b >> 0x18) << 0x10 | (color_b >> 8) << 0x18;
  blink_pkt_channel = channel;
  protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
  protocol_sendcfg_version(sendcfg_req_buf,1);
  protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
  protocol_send(sendcfg_req_buf,k_cmd_light_blink_0x1158,&blink_pkt_b0,k_light_blink_payload_len);
  return;
}


