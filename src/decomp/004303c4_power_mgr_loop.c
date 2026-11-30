/* 004303c4 power_mgr_loop */

void power_mgr_loop(void)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[6162];
#define switch_cmd_ch0 (*( char * )( __frame + 0 ))
#define switch_cmd_ch1 (*( char * )( __frame + 1 ))
#define switch_cmd_ch2 (*( char * )( __frame + 2 ))

  switch_cmd_ch0 = '\0';
  switch_cmd_ch1 = '\0';
  switch_cmd_ch2 = '\0';
  if ((g_power_mgr_switch_current_ch0 == g_power_mgr_switch_target_ch0) || (g_power_mgr_switch_target_ch0 == '\0')) {
    if ((g_power_mgr_switch_current_ch1 == g_power_mgr_switch_target_ch1) || (g_power_mgr_switch_target_ch1 == '\0')) {
      if (g_power_mgr_switch_current_ch2 == g_power_mgr_switch_target_ch2._0_1_) {
        return;
      }
      if (g_power_mgr_switch_target_ch2._0_1_ == '\0') {
        return;
      }
      switch_cmd_ch2 = g_power_mgr_switch_target_ch2._0_1_;
    }
    else {
      switch_cmd_ch1 = g_power_mgr_switch_target_ch1;
    }
  }
  else {
    switch_cmd_ch0 = g_power_mgr_switch_target_ch0;
  }
  protocol_sendcfg_receiver(sendcfg_buf,0xf,0,0);
  protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
  protocol_sendcfg_version(sendcfg_buf,1);
  protocol_send(sendcfg_buf,0x1802,&switch_cmd_ch0,3);
  return;
}


