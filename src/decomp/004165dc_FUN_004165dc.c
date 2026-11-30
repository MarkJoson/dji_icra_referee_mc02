/* 004165dc ui_page_wifi_info_cb (was FUN_004165dc) */
void ui_page_wifi_info_cb(int page) __asm__("FUN_004165dc");
void ui_page_wifi_info_cb(int page) /* page: page object with ssid/signal/rssi/rate lines */

{
  int tmp_int; /* reused int scratch */
  char *line_buf; /* text line buffer */
  undefined4 rssi_f; /* rssi as float */
  char *param0;
  double rssi_value; /* rssi as double */
  
  tmp_int = WIFI_GetCurConnSsidType();
  if ((tmp_int == 0) || (tmp_int = WIFI_GetCurConnSsidType(), tmp_int == 5)) {
    param0 = *(char **)(page + 0x14);
    line_buf = (char *)WIFI_GetCurSsid();
    sprintf(param0,"SSID:%s",line_buf);
  }
  else {
    strcpy(*(char **)(page + 0x14),"SSID:********");
  }
  line_buf = *(char **)(page + 0x18);
  tmp_int = WIFI_GetCurSignal();
  sprintf(line_buf,"Signal:%2d dBm",tmp_int);
  line_buf = *(char **)(page + 0x1c);
  rssi_f = WIFI_GetCurRssi();
  rssi_f = __floatunsisf(rssi_f);
  rssi_f = __divsf3(rssi_f,k_wifi_rssi_scale);
  __extendsfdf2(rssi_f);
  sprintf(line_buf,"Rssi:%3.2f",rssi_value);
  line_buf = *(char **)(page + 0x20);
  tmp_int = WIFI_GetCurRate();
  sprintf(line_buf,"Rate:%3d MBit/s",tmp_int);
  UiPageSetEvent(page,2);
  CommonUiRefresh(page);
  return;
}


