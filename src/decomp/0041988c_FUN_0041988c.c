/* 0041988c ui_page_read_version_cb (was FUN_0041988c) */
#define k_ui_version_table_size 0x40
#define k_ui_read_version_event_id 0x80
#define k_ui_version_table_count 0x10
#define k_ui_event_short_enter 4
void ui_page_read_version_cb(int page) __asm__("FUN_0041988c");
void ui_page_read_version_cb(int page) /* page: read version page */

{
  int tmp_i; /* event/rssi result */
  uint ver_word; /* version word */
  unsigned char __pad16[16]; unsigned char __frame[275];
#define mac_word (*( uint * )( __frame + 0 )) /* mac high word */
#define mac_low (*( undefined2 * )( __frame + 4 )) /* mac low half */

  undefined4 *work_page; /* ip holder/module list page */
  undefined4 *app_info_page; /* app info page */
  
  CommonUiRefresh();
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    switch(*(char *)(page + 4) + -1) {
    case '\0':
      g_ui_read_version_module_type = 1;
      break;
    case '\x01':
      g_ui_read_version_module_type = 2;
      break;
    case '\x02':
      g_ui_read_version_module_type = 0xf;
      break;
    case '\x03':
      g_ui_read_version_module_type = 3;
      break;
    case '\x04':
      g_ui_read_version_module_type = 4;
      break;
    case '\x05':
      g_ui_read_version_module_type = 5;
      break;
    case '\x06':
      g_ui_read_version_module_type = 6;
      break;
    case '\a':
      g_ui_read_version_module_type = 0xe;
      break;
    case '\b':
      g_ui_read_version_module_type = 0x10;
      break;
    case '\t':
      g_ui_read_version_module_type = 0x20;
      break;
    case '\n':
      g_ui_read_version_module_type = 0x21;
      break;
    case '\v':
      g_ui_read_version_module_type = 0x22;
      break;
    default:
      goto switchD_004198ec_default;
    }
    oled_clear(0);
    if (g_ui_read_version_module_type == 1) {
      UiPageDynamicInit(&app_info_page,4,0);
      if (app_info_page == (undefined4 *)0x0) {
        return;
      }
      *app_info_page = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)app_info_page + 5) = 4;
      *(undefined1 *)(app_info_page + 1) = 1;
      mac_word = 0;
      mac_low = 0;
      work_page = (undefined4 *)0x0;
      ver_word = sysparam_get_appver();
      sprintf((char *)app_info_page[5],"APP:%d.%d.%d.%d",ver_word >> 0x18,ver_word >> 0x10 & 0xff,
              ver_word >> 8 & 0xff,ver_word & 0xff);
      ver_word = sysparam_get_loaderver();
      sprintf((char *)app_info_page[6],"Loader:%d.%d.%d.%d",ver_word >> 0x18,ver_word >> 0x10 & 0xff,
              ver_word >> 8 & 0xff,ver_word & 0xff);
      tmp_i = WIFI_GetCurRssi();
      if (tmp_i != 0) {
        wifi_get_ip(&work_page);
      }
      sprintf((char *)app_info_page[7],"IP  %d.%d.%d.%d",(uint)work_page >> 0x18,
              (uint)work_page >> 0x10 & 0xff,(uint)work_page >> 8 & 0xff,(uint)work_page & 0xff);
      wifi_get_mac(&mac_word);
      sprintf((char *)app_info_page[8],"MAC %02X:%02X:%02X:%02X:%02X:%02X",mac_word >> 0x18,
              mac_word >> 0x10 & 0xff,mac_word >> 8 & 0xff,mac_word & 0xff,(uint)mac_low._0_1_,
              (uint)(byte)mac_low);
      *(undefined1 *)((int)app_info_page + 5) = 4;
      CommonUiRefresh();
    }
    else {
      memset(&g_ui_read_version_table,0,k_ui_version_table_size);
      event_subscribe(ui_list_subs,k_ui_read_version_event_id,0x29,0,read_version_module_info_handle);
      protocol_sendcfg_receiver(&mac_word,g_ui_read_version_module_type & 0xff,7,0x1f);
      protocol_send_v0(&mac_word,k_ui_read_version_event_id,0,0);
      UiTips(page,TIPS_FOR_READ_VERSION,500,0);
      event_msg_process(ui_list_subs);
      event_unsubscribe(ui_list_subs,k_ui_read_version_event_id);
      UiPageDynamicInit(&work_page,k_ui_version_table_count,0);
      if (work_page == (undefined4 *)0x0) {
        return;
      }
      work_page[0x65] = ui_page_read_version_list_cb;
      *work_page = *(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4);
      *(undefined1 *)((int)work_page + 5) = 0;
      *(undefined1 *)(work_page + 1) = 1;
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
switchD_004198ec_default:
  return;
}


