/* 00419390 ui_page_vtm_country_code_cb (was FUN_00419390) */
#define k_cmd_vtm_country_code_set 0x1406
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_vtm_country_code_cb(int page) __asm__("FUN_00419390");
void ui_page_vtm_country_code_cb(int page) /* page: vtm country code page */

{
  char sel_index; /* selected line index */
  int event_pending; /* pending event flag */
  undefined1 cfg_buf [28]; /* protocol send config buffer */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      g_ui_vtm_country_code = 1;
    }
    else if (sel_index == '\x03') {
      g_ui_vtm_country_code = 2;
    }
    else {
      g_ui_vtm_country_code = 0xff;
      if (sel_index == '\x01') {
        g_ui_vtm_country_code = 0;
      }
    }
    protocol_sendcfg_receiver(cfg_buf,4,7,0x1f);
    protocol_sendcfg_attr(cfg_buf,1,0,0,0);
    protocol_sendcfg_version(cfg_buf,1);
    protocol_send(cfg_buf,k_cmd_vtm_country_code_set,&g_ui_vtm_country_code,1);
    UiTips(page,TIPS_COMMAND_SENT,2000,1);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  CommonUiRefresh(page);
  return;
}


