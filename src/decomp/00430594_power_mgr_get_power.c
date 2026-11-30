/* 00430594 power_mgr_get_power */

undefined4 power_mgr_get_power(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_power1;
  }
  if (channel_id == 0) {
    return g_power_mgr_power0;
  }
  if (channel_id == 2) {
    return g_power_mgr_power2;
  }
  return 0;
}


