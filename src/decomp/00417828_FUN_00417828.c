/* 00417828 FUN_00417828 (added from Ghidra) */

/* WARNING: Removing unreachable block (ram,0x00417ebc) */

/* file-local main-page constants */
#define k_ui_event_refresh 1 /* page refresh event bit */
#define k_ui_event_poll_mask 3 /* refresh (1) | redraw (2) event bits polled by this page */
#define k_ui_main_page_scroll_state 0x48afac /* main-page scroll_text state object */
#define k_ui_wifi_signal_max_bars 5 /* wifi signal icon level is clamped to 5 bars */
#define k_ui_wifi_rssi_full_scale 0x46 /* rssi scale (70 dBm) used by the 5-bar mapping */
#define k_ui_icon_entry_stride 8 /* step between icon table entries */
#define k_module_errno_offline 0xff /* module_state_errno_get result for an offline/absent module */
#define k_module_server_id 0x20 /* module-online bit for the server link */
#define k_main_page_module_last 0x20 /* last module slot visited by the fault scroller */
#define k_main_page_module_limit 0x21 /* one past the last module slot */

void FUN_00417828(undefined4 page) /* page: main-page UI page object */

{
  uint tmp_word; /* reused scratch: module errno / work mode / fun mask */
  int tmp_i; /* reused scratch: rssi, ssid type, event flag */
  int conn_ssid_type; /* currently connected ssid type */
  int tmp_rc; /* event flag/call result, reused as network icon index */
  int event_conn_type; /* connected ssid type inside the redraw path */
  undefined1 *msg_format; /* status line format string */
  undefined4 module_name; /* module name string */
  undefined4 module_errno; /* module errno value */
  undefined4 status_str; /* module status code string */
  uint shift_result; /* result of the 64-bit module-mask shift */
  uint signal_level; /* wifi signal bar level 1..5 (briefly holds a cached module state) */
  char fault_count; /* number of offline + fault modules */
  byte scan_index; /* current module fault-scroller index */
  byte next_scan_index; /* candidate next scroller index while searching */
  char fault_inuse_buf [8]; /* module_state_errno_fault_inuse_get output buffer */
  uint fault_mask_hi; /* fault mask high word written into fault_inuse_buf */
  uint fault_mask_lo; /* fault mask low word written into fault_inuse_buf */
  char real_offline_buf [8]; /* RobotState_ModuleGetRealOffline output buffer */
  uint offline_mask_hi; /* offline mask high word written into real_offline_buf */
  uint offline_mask_lo; /* offline mask low word written into real_offline_buf */
  uint offline_hi_copy; /* working copy of offline_mask_hi */
  uint offline_lo_copy; /* working copy of offline_mask_lo */
  uint fault_hi_copy; /* working copy of fault_mask_hi */
  int scan_dir; /* module scan direction: 0 = forward, else backward */
  uint bad_module_mask_hi; /* combined offline|fault mask high word */
  uint bad_module_mask_lo; /* combined offline|fault mask low word */

  if ((g_sysparam_factory_pending == '\x01') && (beginning_flag != '\0')) {
    oled_clear(0);
    oled_show_text(0,0,0x80,0x40,2,MAIN_FACTORY_TIP);
    goto LAB_00417e6c;
  }
  RobotState_ModuleGetRealOffline(real_offline_buf);
  module_state_errno_fault_inuse_get(fault_inuse_buf);
  fault_count = real_offline_buf[0];
  offline_hi_copy = offline_mask_hi;
  offline_lo_copy = offline_mask_lo;
  fault_hi_copy = fault_mask_hi;
  if (((cRam00488730 != fault_inuse_buf[0]) || (cRam00488731 != real_offline_buf[0])) ||
     (signal_level = (uint)bRam0048872f, tmp_word = module_state_errno_get(g_main_page_module_scan_index), signal_level != tmp_word)) {
    cRam00488730 = fault_inuse_buf[0];
    cRam00488731 = real_offline_buf[0];
    bRam0048872f = module_state_errno_get(g_main_page_module_scan_index);
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_word = RobotState_GetWorkMode();
  if (bRam0048872e != tmp_word) {
    bRam0048872e = (byte)tmp_word;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_i = WIFI_GetCurRssi();
  if (tmp_i == 0) {
    tmp_i = WIFI_GetSetupSsidType();
    conn_ssid_type = WIFI_GetCurConnSsidType();
    signal_level = 0;
    if ((tmp_i == conn_ssid_type) && (tmp_i = WIFI_GetCurConnSsidType(), tmp_i != 0)) {
      tmp_i = 1;
      goto LAB_00417ea8;
    }
  }
  else {
LAB_00417ea8:
    signal_level = (uint)(tmp_i * k_ui_wifi_signal_max_bars) / k_ui_wifi_rssi_full_scale + 1;
  }
  if (k_ui_wifi_signal_max_bars < signal_level) {
    signal_level = k_ui_wifi_signal_max_bars;
  }
  if (bRam0048872d != signal_level) {
    bRam0048872d = (byte)signal_level;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_i = WIFI_GetSetupSsidType();
  conn_ssid_type = WIFI_GetCurConnSsidType();
  if ((iRam0048afa4 != tmp_i) || (iRam0048afa0 != conn_ssid_type)) {
    iRam0048afa0 = conn_ssid_type;
    iRam0048afa4 = tmp_i;
    UiPageSetEvent(page,k_ui_event_refresh);
  }
  tmp_rc = UiPageGetEvent(page,k_ui_event_poll_mask);
  if (tmp_rc != 0) {
    fault_count = fault_inuse_buf[0] + fault_count;
    if (fault_count == '\0') {
      scroll_text_clear(k_ui_main_page_scroll_state);
      oled_show_picture(0,0,&k_ui_main_page_full_image,0);
      tmp_rc = WIFI_GetSetupSsidType();
      if (tmp_rc != 0) {
        tmp_rc = WIFI_GetSetupSsidType();
        event_conn_type = WIFI_GetCurConnSsidType();
        if (tmp_rc == event_conn_type) {
          tmp_rc = RobotState_ModuleIsOnLine(k_module_server_id);
          if (tmp_rc != 0) goto LAB_00417d94;
          msg_format = MAIN_PAGE_LOGGING_IN;
        }
        else {
          msg_format = MAIN_PAGE_WIFI_CONNECTING;
        }
        buffer_TextPrintf(0,0,0x34,0,msg_format);
      }
    }
    else {
      oled_clear(0);
      oled_show_picture(0x10,10,&k_ui_main_page_fault_icon,0);
      if (fault_count == '\x01') {
        msg_format = MAIN_PAGE_SINGLE_MODULE_STRFMT;
      }
      else {
        msg_format = MAIN_PAGE_MUTI_MODULE_STRFMT;
      }
      buffer_TextPrintf(0,0x3c,0x12,0,msg_format,fault_count);
      buffer_TextPrintf(0,0x40,0x22,0,MAIN_PAGE_MODULE_FAULT);
      scan_dir = (int)g_main_page_module_scan_dir;
      bad_module_mask_hi = fault_hi_copy | offline_hi_copy;
      bad_module_mask_lo = bad_module_mask_lo | offline_lo_copy;
      scan_index = g_main_page_module_scan_index;
      while (__lshrdi3(bad_module_mask_hi,bad_module_mask_lo,scan_index), (shift_result & 1) == 0) {
        if (scan_dir == 0) {
          next_scan_index = scan_index + 1;
          scan_index = 0;
        }
        else {
          next_scan_index = scan_index - 1;
          scan_index = k_main_page_module_last;
        }
        if (next_scan_index < k_main_page_module_limit) {
          scan_index = next_scan_index;
        }
      }
      g_main_page_module_scan_index = scan_index;
      if (fault_count == '\x01') {
        tmp_rc = module_state_errno_get(scan_index);
        if (tmp_rc == k_module_errno_offline) {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          scroll_text(k_ui_main_page_scroll_state,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,module_name);
        }
        else {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          module_errno = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_status_code_str_get(status_str);
          scroll_text(k_ui_main_page_scroll_state,0,0x34,0x80,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,module_name,module_errno,status_str);
        }
      }
      else {
        tmp_rc = module_state_errno_get(scan_index);
        if (tmp_rc == k_module_errno_offline) {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          scroll_text(k_ui_main_page_scroll_state,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_OFFLINE_STRFMT,module_name);
        }
        else {
          module_name = GetModuleNameStr(g_main_page_module_scan_index);
          module_errno = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_state_errno_get(g_main_page_module_scan_index);
          status_str = module_status_code_str_get(status_str);
          scroll_text(k_ui_main_page_scroll_state,0xc,0x34,0x74,2,100,MAIN_PAGE_MODULE_FAULT_STRFMT,module_name,module_errno,status_str);
        }
        oled_show_picture(0,0x34,&k_ui_main_page_module_list_icon,0);
      }
    }
LAB_00417d94:
    if (tmp_i != 0) {
      if ((tmp_i == 4) || ((tmp_rc = 4, tmp_i != 5 && (tmp_rc = 0, tmp_i == 2)))) {
        tmp_rc = 2;
      }
      if (tmp_i == conn_ssid_type) {
        tmp_rc = tmp_rc + 1;
      }
      oled_show_picture(0x5c,0,&k_ui_main_page_network_icon_table + tmp_rc * k_ui_icon_entry_stride,0);
    }
    oled_show_picture(0x68,0,&k_ui_main_page_wifi_signal_icon_table + signal_level * k_ui_icon_entry_stride,0);
    if (tmp_word != 2) {
      oled_show_picture(2,0,&k_ui_main_page_hp_icon,0);
    }
    tmp_word = sysparam_get_fun_mask();
    if ((tmp_word & 8) != 0) {
      oled_show_picture(0x74,0xc,&k_ui_main_page_base_shield_icon,0);
    }
    UiPageCleanEvent(page,k_ui_event_refresh);
  }
  scroll_text_refresh(k_ui_main_page_scroll_state);
LAB_00417e6c:
  oled_refresh();
  return;
}


