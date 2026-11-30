/* 00425384 light_manager_send_charge_cmd_0x1157 (was FUN_00425384) */
#define k_light_cmd_charge 0x1157
#define k_light_pkt_prefix 0xfe
void light_manager_send_charge_cmd_0x1157(uint color,undefined4 hp_percent,uint charge_duration) __asm__("FUN_00425384");
void light_manager_send_charge_cmd_0x1157(uint color,undefined4 hp_percent,uint charge_duration)

{
  /* wave 2: cmd 0x1157 charge packet image; hp_percent is scaled to 0..30. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined4 scaled_level_f;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65304];
#define charge_pkt_prefix (*( undefined1 * )( __frame + 0 ))
#define charge_pkt_version (*( undefined1 * )( __frame + 1 ))
#define charge_pkt_attr (*( undefined1 * )( __frame + 2 ))
#define charge_pkt_reserved (*( undefined1 * )( __frame + 3 ))
#define charge_pkt_level (*( undefined1 * )( __frame + 4 ))
#define charge_pkt_effect (*( undefined1 * )( __frame + 5 ))
#define charge_pkt_flag_a (*( undefined1 * )( __frame + 6 ))
#define charge_pkt_flag_b (*( undefined1 * )( __frame + 7 ))
#define charge_pkt_duration (*( uint * )( __frame + 8 ))
#define charge_pkt_color (*( uint * )( __frame + 12 ))

  charge_pkt_version = 1;
  charge_pkt_attr = 1;
  charge_pkt_prefix = k_light_pkt_prefix;
  charge_pkt_reserved = 0;
  scaled_level_f = __floatsisf(hp_percent);
  scaled_level_f = __divsf3(scaled_level_f,k_common_percent_scale_100);
  scaled_level_f = __mulsf3(scaled_level_f,k_light_scale_30);
  charge_pkt_level = __fixunssfsi(scaled_level_f);
  charge_pkt_effect = 2;
  charge_pkt_duration = charge_duration << 0x18 | charge_duration >> 0x18 | (charge_duration & 0xff0000) >> 8 | (charge_duration & 0xff00) << 8
  ;
  charge_pkt_color = (color >> 0x10 & 0xff) << 8 | (color >> 0x18) << 0x10 | (color >> 8) << 0x18;
  charge_pkt_flag_a = 1;
  charge_pkt_flag_b = 0;
  protocol_sendcfg_receiver(sendcfg_ctx,5,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,k_light_cmd_charge,&charge_pkt_prefix,0x10);
  return;
}


