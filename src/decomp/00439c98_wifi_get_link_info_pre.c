/* 00439c98 wifi_get_link_info_pre */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_get_link_info_pre(void)

{
  undefined1 tmp_buf [132];
  
  memset(tmp_buf,0,0x80);
  get_popen_result("iwinfo > /tmp/wifi.info",tmp_buf,0x80,0);
  return;
}


