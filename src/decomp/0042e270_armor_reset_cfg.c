/* 0042e270 armor_reset_cfg */
#define k_armor_cmd_reset_cfg 0x1018

void armor_reset_cfg(void)

{
  undefined1 cfg [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define reset_payload (*( undefined1 (*)[12] )( __frame + 0 ))
  reset_payload[0] = 0;
  protocol_sendcfg_receiver(cfg,2,7,0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,1,0,0,0);
  protocol_send(cfg,k_armor_cmd_reset_cfg,reset_payload,1);
  return;
}


