/* 004304a4 power_mgr_get_switch_state_taget */

void power_mgr_get_switch_state_taget(undefined1 *state_out)

{
  undefined1 target_ch2;
  
  *state_out = g_power_mgr_switch_target_ch0;
  target_ch2 = g_power_mgr_switch_target_ch2._0_1_;
  state_out[1] = g_power_mgr_switch_target_ch1;
  state_out[2] = target_ch2;
  return;
}


