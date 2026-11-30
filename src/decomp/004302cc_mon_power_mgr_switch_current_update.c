/* 004302cc mon_power_mgr_switch_current_update */

void mon_power_mgr_switch_current_update(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define switch_current_ch0 (*( undefined1 * )( __frame + 0 ))
#define switch_current_ch1 (*( undefined1 * )( __frame + 1 ))
#define switch_current_ch2 (*( undefined1 * )( __frame + 2 ))

  switch_current_ch0 = 0;
  switch_current_ch1 = 0;
  switch_current_ch2 = 0;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1802,&switch_current_ch0,3);
  return;
}


