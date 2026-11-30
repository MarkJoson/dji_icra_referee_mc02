/* 00430360 power_mgr_config */

void power_mgr_config(int channel_id,undefined1 switch_state)

{
  mon_power_mgr_switch_current_update();
  if (channel_id == 1) {
    g_power_mgr_switch_target_ch1 = switch_state;
  }
  else if (channel_id == 0) {
    g_power_mgr_switch_target_ch0 = switch_state;
  }
  else if (channel_id == 2) {
    g_power_mgr_switch_target_ch2._0_1_ = switch_state;
  }
  return;
}


