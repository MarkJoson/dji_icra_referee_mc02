/* 004304f4 power_mgr_get_voltage */

undefined4 power_mgr_get_voltage(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_voltage1;
  }
  if (channel_id == 0) {
    return g_power_mgr_voltage0;
  }
  if (channel_id == 2) {
    return g_power_mgr_voltage2;
  }
  return 0;
}


