/* 0042835c com_svrsock_write_rmtool */

void com_svrsock_write_rmtool(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rmtool(buf,len);
  return;
}


