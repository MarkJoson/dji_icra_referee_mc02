/* 0041a09c ui_page_wifi_setup_cb (was FUN_0041a09c) */
#define k_wifi_ssid_text_size 0x15
#define k_wifi_scan_max_count 0x10
#define k_ui_wifi_status_y 0x18
#define k_wifi_info_line_count 4
#define k_ui_event_short_enter 4
void ui_page_wifi_setup_cb(int page) __asm__("FUN_0041a09c");
void ui_page_wifi_setup_cb(int page) /* page: wifi setup page */

{
  int tmp_i; /* event/scan index/strcmp result */
  char *ssid; /* ssid string */
  undefined1 *tip_text; /* tip text */
  undefined4 wait_key; /* wait-for-key flag */
  char *param0;
  undefined4 *cfg_page_buf [3]; /* protocol/dynamic page buffer */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    return;
  }
  switch(*(char *)(page + 4) + -1) {
  case '\0':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,TIPS_WIFI_SCANNING);
    WIFI_StartScanSsid();
    tmp_i = WIFI_GetScanStatus();
    if (tmp_i == 2) {
      UiPageDynamicInit(cfg_page_buf,k_wifi_scan_max_count,0);
      if (cfg_page_buf[0] == (undefined4 *)0x0) {
        return;
      }
      cfg_page_buf[0][0x65] = ui_page_wifi_scan_list_cb;
      tmp_i = 0;
      oled_clear(0);
      do {
        ssid = (char *)WIFI_GetScanSsid(tmp_i);
        if (*ssid == '\0') break;
        param0 = (char *)cfg_page_buf[0][tmp_i + 5];
        ssid = (char *)WIFI_GetScanSsid(tmp_i);
        tmp_i = tmp_i + 1;
        snprintf(param0,k_wifi_ssid_text_size,"%d: %s",tmp_i,ssid);
      } while (tmp_i != k_wifi_scan_max_count);
      *cfg_page_buf[0] = LINE_NAME_WIFI_SCAN;
      *(char *)((int)cfg_page_buf[0] + 5) = (char)tmp_i;
      *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
      goto LAB_0041a2ac;
    }
    tip_text = TIPS_WIFI_SCAN_TIMEOUT;
    wait_key = 0;
    goto LAB_0041a33c;
  case '\x01':
    sysparam_set_remember_ssid("uNkNoWn1297nxiFwp2Lk");
    WIFI_ConnToSsidType(0);
    tmp_i = sysparam_save();
    if (tmp_i != 0) goto switchD_0041a108_default;
    tip_text = TIPS_WIFI_FORGET_SUCCESS;
    goto LAB_0041a334;
  case '\x02':
    UiPageDynamicInit(cfg_page_buf,k_wifi_info_line_count,0);
    if (cfg_page_buf[0] == (undefined4 *)0x0) {
      return;
    }
    cfg_page_buf[0][0x65] = ui_page_wifi_info_cb;
    *cfg_page_buf[0] = LINE_NAME_WIFI_INFO;
    *(undefined1 *)(cfg_page_buf[0] + 1) = 1;
    *(undefined1 *)((int)cfg_page_buf[0] + 5) = k_wifi_info_line_count;
    ui_page_wifi_info_cb();
LAB_0041a2ac:
    CommonUiRefresh(cfg_page_buf[0]);
    goto switchD_0041a108_default;
  case '\x03':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(1);
    ssid = (char *)WIFI_GetCurSsid();
    if (*ssid != '\0') {
      tip_text = rm_game_ssid_ext;
LAB_0041a30c:
      tmp_i = strcmp(ssid,tip_text);
      if (tmp_i != 0) {
        tip_text = TIPS_WIFI_CONNECT_TIMEOUT;
        goto LAB_0041a334;
      }
    }
    break;
  case '\x04':
    oled_clear_ll(0);
    buffer_TextPrintf(1,0,k_ui_wifi_status_y,0,MAIN_PAGE_WIFI_CONNECTING);
    WIFI_ConnToSsidType(2);
    ssid = (char *)WIFI_GetCurSsid();
    if (*ssid != '\0') {
      tip_text = rm_ready_ssid_ext;
      goto LAB_0041a30c;
    }
    break;
  default:
    goto switchD_0041a108_default;
  }
  tip_text = TIPS_WIFI_CONNECT_SUCCESS;
LAB_0041a334:
  wait_key = 1;
LAB_0041a33c:
  UiTips(page,tip_text,1000,wait_key);
switchD_0041a108_default:
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


