/* 004250b4 light_manager_send_bar_level_cmd_0x1156 (was FUN_004250b4) */
#define k_light_cmd_bar_level 0x1156
#define k_light_pkt_prefix 0xfe
void light_manager_send_bar_level_cmd_0x1156(uint color,undefined1 bar_level) __asm__("FUN_004250b4");
void light_manager_send_bar_level_cmd_0x1156(uint color,undefined1 bar_level)

{
  /* wave 2: cmd 0x1156 payload image: 0xfe prefix, version, attr, bar level, packed color. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[4454];
#define bar_pkt_prefix (*( undefined1 * )( __frame + 0 ))
#define bar_pkt_version (*( undefined1 * )( __frame + 1 ))
#define bar_pkt_attr (*( undefined1 * )( __frame + 2 ))
#define bar_pkt_level (*( undefined1 * )( __frame + 3 ))
#define bar_pkt_color (*( uint * )( __frame + 4 ))

  bar_pkt_prefix = k_light_pkt_prefix;
  bar_pkt_version = 1;
  bar_pkt_attr = 1;
  bar_pkt_color = (color & 0xff0000) >> 8 | (color >> 0x18) << 0x10 | (color >> 8) << 0x18;
  bar_pkt_level = bar_level;
  protocol_sendcfg_receiver(sendcfg_ctx,5,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_light_cmd_bar_level,&bar_pkt_prefix,8);
  return;
}


