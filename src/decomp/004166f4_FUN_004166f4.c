/* 004166f4 ui_page_inquire_ext_mon_cb (was FUN_004166f4) */
#define k_ui_event_short_enter 4
#define k_ui_event_refresh_req 0x10
#define k_ui_ext_mon_entry_stride 0x15
void ui_page_inquire_ext_mon_cb(int page) __asm__("FUN_004166f4");
void ui_page_inquire_ext_mon_cb(int page) /* page: page object listing extended module info */

{
  int tmp_i; /* event flag/entry index */
  undefined1 *display_mode; /* display mode pointer */
  uint sn_value; /* module serial number word */
  char *param6;
  char *param0;
  undefined1 cfg_buf [24]; /* protocol send config buffer */
  
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    memset(&g_ui_ext_mon_info_table,0,0xa8);
    memset(&g_ui_ext_mon_info_text,0,0xc0);
    protocol_sendcfg_receiver(cfg_buf,0xff,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,1,0,0,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,0x39a0,0,0);
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    if (*(char *)(page + 4) == '\x01') {
      display_mode = LINE_NAME_SET_DISPLAY_VERSION;
      if (*(undefined1 **)(page + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
        display_mode = LINE_NAME_SET_DISPLAY_NAME;
      }
      *(undefined1 **)(page + 0x14) = display_mode;
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
    UiPageSetEvent(page,k_ui_event_refresh_req);
  }
  if (g_ui_ext_mon_info_dirty != '\0') {
    g_ui_ext_mon_info_dirty = '\0';
    *(undefined1 *)(page + 5) = 1;
    param0 = &g_ui_ext_mon_info_text;
    param6 = (char *)0x48b1c5;
    tmp_i = 0;
    do {
      if (param6[-5] != '\0') {
        if (*(undefined1 **)(page + 0x14) == LINE_NAME_SET_DISPLAY_VERSION) {
          snprintf(param0,0x18,"%02X-%X-%X:%s",(uint)(byte)param6[0xe],
                   (uint)((byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] >> 5),
                   (byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] & 0x1f,param6);
        }
        else {
          sn_value = *(uint *)((int)&g_ui_ext_mon_entry_sn + tmp_i * k_ui_ext_mon_entry_stride);
          snprintf(param0,0x18,"%02X-%X-%X:V%d:%d:%d:%d",(uint)(byte)param6[0xe],
                   (uint)((byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] >> 5),
                   (byte)(&g_ui_ext_mon_entry_version)[tmp_i * k_ui_ext_mon_entry_stride] & 0x1f,sn_value & 0xff,(sn_value & 0xff00) >> 8,
                   (sn_value >> 8 & 0xff00) >> 8,sn_value >> 0x18);
        }
        *(char *)(page + 5) = *(char *)(page + 5) + '\x01';
      }
      tmp_i = tmp_i + 1;
      param0 = param0 + 0x18;
      param6 = param6 + k_ui_ext_mon_entry_stride;
    } while (tmp_i != 8);
    UiPageSetEvent(page,1);
  }
  CommonUiRefresh(page);
  return;
}


