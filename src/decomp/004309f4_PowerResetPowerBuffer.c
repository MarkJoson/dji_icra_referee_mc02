/* 004309f4 PowerResetPowerBuffer */

void PowerResetPowerBuffer(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define reset_resp (*( undefined1 (*)[8] )( __frame + 0 ))
  g_power_mgr_calc_buffer = __floatsisf((int)g_power_mgr_calc_limit);
  reset_resp[0] = 0;
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1806,reset_resp,1);
  return;
}


