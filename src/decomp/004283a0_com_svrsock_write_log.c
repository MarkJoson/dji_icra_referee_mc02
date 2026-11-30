/* 004283a0 com_svrsock_write_log */

void com_svrsock_write_log(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rm_log(buf,len);
  return;
}


