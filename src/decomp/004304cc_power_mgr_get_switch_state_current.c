/* 004304cc power_mgr_get_switch_state_current */

void power_mgr_get_switch_state_current(undefined1 *state_out)

{
  undefined1 current_ch2;
  
  *state_out = g_power_mgr_switch_current_ch0;
  current_ch2 = g_power_mgr_switch_current_ch2;
  state_out[1] = g_power_mgr_switch_current_ch1;
  state_out[2] = current_ch2;
  return;
}


