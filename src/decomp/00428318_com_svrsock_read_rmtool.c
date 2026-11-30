/* 00428318 com_svrsock_read_rmtool */

void com_svrsock_read_rmtool(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_receive_rmtool(buf,len);
  return;
}


