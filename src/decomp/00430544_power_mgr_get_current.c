/* 00430544 power_mgr_get_current */

undefined4 power_mgr_get_current(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_current1;
  }
  if (channel_id == 0) {
    return g_power_mgr_current0;
  }
  if (channel_id == 2) {
    return g_power_mgr_current2;
  }
  return 0;
}


