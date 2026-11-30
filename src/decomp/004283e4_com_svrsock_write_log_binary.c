/* 004283e4 com_svrsock_write_log_binary */

void com_svrsock_write_log_binary(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rm_log_binary(buf,len);
  return;
}


