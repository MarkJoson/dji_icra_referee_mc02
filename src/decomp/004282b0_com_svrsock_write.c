/* 004282b0 com_svrsock_write */

void com_svrsock_write(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send(buf,len);
  return;
}


