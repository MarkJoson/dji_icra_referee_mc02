/* 004316ac WIFI_StartScanSsid */

void WIFI_StartScanSsid(void)

{
  uint scan_len;
  uint entry_len;
  char *p_ssid_cursor;
  int entry_offset;
  uint ssid_count;
  uint scan_idx;
  uint next_entry_len;
  unsigned char __pad16[16]; unsigned char __frame[536];
#define scan_raw_buf (*( char (*)[528] )( __frame + 0 ))
  char test_ssid_buf [24];
  
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_scan_status = 1;
  p_ssid_cursor = &g_wifi_scan_ssid_buf;
  do {
    p_ssid_cursor = strcpy(p_ssid_cursor,"...");
    p_ssid_cursor = p_ssid_cursor + 0x20;
  } while (p_ssid_cursor != g_wifi_setup_ssid_buf);
  if (g_wifi_scan_test_mode == 0) {
    scan_len = wifi_scan_ssid(scan_raw_buf,0x210);
  }
  else {
    memcpy(test_ssid_buf,"Test1\r\nTest2\r\nTest3\r\n",0x16);
    strncpy(scan_raw_buf,test_ssid_buf,0x210);
    scan_len = strlen(test_ssid_buf);
  }
  if ((int)scan_len < 1) {
    strcpy(&g_wifi_scan_ssid_buf,"something wrong.");
  }
  else {
    ssid_count = 0;
    p_ssid_cursor = scan_raw_buf;
    entry_len = 0;
    for (scan_idx = 0; scan_idx < (scan_len & 0xffff); scan_idx = scan_idx + 1 & 0xff) {
      entry_offset = ssid_count * 0x20;
      if (*p_ssid_cursor == '\n') {
        ssid_count = ssid_count + 1 & 0xff;
        (&g_wifi_scan_ssid_buf)[entry_offset + entry_len] = 0;
        if (0xf < ssid_count) goto LAB_00431830;
        next_entry_len = 0;
      }
      else {
        next_entry_len = entry_len + 1 & 0xff;
        (&g_wifi_scan_ssid_buf)[entry_offset + entry_len] = *p_ssid_cursor;
        if (0x1f < next_entry_len) {
          next_entry_len = 0x1f;
        }
      }
      p_ssid_cursor = p_ssid_cursor + 1;
      entry_len = next_entry_len;
    }
    if (entry_len < 0x20) {
      (&g_wifi_scan_ssid_buf)[ssid_count * 0x20 + entry_len] = 0;
    }
  }
LAB_00431830:
  g_wifi_scan_status = 2;
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return;
}


