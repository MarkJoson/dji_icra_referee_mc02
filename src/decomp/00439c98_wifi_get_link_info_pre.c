/* 00439c98 wifi_get_link_info_pre */

void wifi_get_link_info_pre(void)

{
  undefined1 auStack_88 [132];
  
  memset(auStack_88,0,0x80);
  get_popen_result("iwinfo > /tmp/wifi.info",auStack_88,0x80,0);
  return;
}


