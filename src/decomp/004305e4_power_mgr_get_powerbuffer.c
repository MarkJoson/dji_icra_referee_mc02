/* 004305e4 power_mgr_get_powerbuffer */

undefined4 power_mgr_get_powerbuffer(int channel_id)

{
  if (channel_id == 1) {
    return g_power_mgr_power_buffer1;
  }
  if (channel_id == 0) {
    return g_power_mgr_power_buffer0;
  }
  if (channel_id == 2) {
    return g_power_mgr_power_buffer2;
  }
  return 0;
}


