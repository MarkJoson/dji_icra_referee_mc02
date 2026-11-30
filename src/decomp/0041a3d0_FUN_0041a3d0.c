/* 0041a3d0 ui_page_wifi_scan_list_cb (was FUN_0041a3d0) */
#define k_ui_scan_index_none 0xffffffff
#define k_wifi_ssid_max_len 0x1f
#define k_wifi_connect_retry_count 10
#define k_ui_oled_line_width 0x80
#define k_ui_event_enter_mask 0xc
#define k_ui_event_short_enter 4
#define k_ui_event_long_enter 8
void ui_page_wifi_scan_list_cb(int page) __asm__("FUN_0041a3d0");
void ui_page_wifi_scan_list_cb(int page) /* page: wifi scan list page */

{
  int tmp_i; /* event/loop/strcmp scratch */
  char *cur_ssid; /* current ssid */
  size_t ssid_len; /* ssid length */
  char *scan_ssid; /* scanned ssid */
  int cmp_rc; /* strcmp result */
  undefined4 ssid_val; /* ssid value/handle */
  undefined1 *tip_text; /* tip text */
  uint scan_idx; /* selected scan index */
  
  scan_idx = k_ui_scan_index_none;
  if (*(byte *)(page + 4) != 0) {
    scan_idx = (int)((*(byte *)(page + 4) - 1) * 0x1000000) >> 0x18;
  }
  CommonUiRefresh(page);
  tmp_i = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (tmp_i == 0) {
    return;
  }
  if (-1 < (int)scan_idx) {
    oled_clear_ll(0);
    cur_ssid = (char *)WIFI_GetScanSsid(scan_idx);
    ssid_len = strlen(cur_ssid);
    if ((ssid_len & 0xffff) < k_wifi_ssid_max_len) {
      buffer_TextPrintf(1,0,0xc,0,TIPS_WIFI_CONNECTING);
      cur_ssid = (char *)WIFI_GetScanSsid(scan_idx);
      ssid_len = strlen(cur_ssid);
      ssid_val = WIFI_GetScanSsid(scan_idx);
      buffer_TextPrintf(1,k_ui_oled_line_width - ((int)(ssid_len * 0x6000000) >> 0x18) >> 1,0x18,0,"%s",ssid_val);
      ssid_val = WIFI_GetScanSsid(scan_idx);
      tmp_i = k_wifi_connect_retry_count;
      WIFI_ConnToCostomerSsid(ssid_val);
      RobotState_SetArea(7);
      do {
        cur_ssid = (char *)WIFI_GetCurSsid();
        scan_ssid = (char *)WIFI_GetScanSsid(scan_idx);
        cmp_rc = strcmp(cur_ssid,scan_ssid);
        if (cmp_rc == 0) break;
        buffer_TextPrintf(1,0,0x28,0,TIPS_WIFI_CONNECT_LAST,tmp_i);
        tmp_i = tmp_i + -1;
        sleepms(1000);
      } while (tmp_i != 0);
      cur_ssid = (char *)WIFI_GetCurSsid();
      scan_ssid = (char *)WIFI_GetScanSsid(scan_idx);
      tmp_i = strcmp(cur_ssid,scan_ssid);
      if (tmp_i == 0) {
        tip_text = TIPS_WIFI_CONNECT_SUCCESS;
      }
      else {
        tip_text = TIPS_WIFI_CONNECT_TIMEOUT;
      }
    }
    else {
      tip_text = TIPS_WIFI_SSID_ILLEGAL;
    }
    UiTips(page,tip_text,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_short_enter);
  tmp_i = UiPageGetEvent(page,k_ui_event_long_enter);
  if (tmp_i != 0) {
    ssid_val = WIFI_GetScanSsid(scan_idx & 0xff);
    sysparam_set_remember_ssid(ssid_val);
    tmp_i = sysparam_save();
    if (tmp_i == 0) {
      UiTips(page,TIPS_WIFI_REMEMBER_SSID_SUCCESS,1000,1);
    }
    UiPageCleanEvent(page,k_ui_event_long_enter);
  }
  tmp_i = sysparam_get_fun_en(0);
  if (tmp_i != 0) {
    sysparam_set_fun_en(0,0);
    sysparam_save();
  }
                    /* WARNING: Could not recover jumptable at 0x0041a63c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)(page + 0x1a4))(page);
  return;
}


