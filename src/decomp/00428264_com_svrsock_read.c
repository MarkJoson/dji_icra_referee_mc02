/* 00428264 com_svrsock_read */

void com_svrsock_read(undefined4 buf,undefined4 len,undefined4 peer_addr)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_receive(buf,len,peer_addr);
  return;
}


