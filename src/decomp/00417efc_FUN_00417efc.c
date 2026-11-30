/* 00417efc ui_page_wifi_setup_game_cb (was FUN_00417efc) */
#define k_ui_event_short_enter 4
void ui_page_wifi_setup_game_cb(int page) __asm__("FUN_00417efc");
void ui_page_wifi_setup_game_cb(int page) /* page: wifi setup game page */

{
  int event_pending; /* pending event flag */
  undefined4 *dyn_page [3]; /* out dynamic page pointer array */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    if (*(char *)(page + 4) == '\x01') {
      UiPageDynamicInit(dyn_page,4,0);
      if (dyn_page[0] == (undefined4 *)0x0) {
        return;
      }
      dyn_page[0][0x65] = ui_page_wifi_info_cb;
      *dyn_page[0] = LINE_NAME_WIFI_INFO;
      *(undefined1 *)(dyn_page[0] + 1) = 1;
      *(undefined1 *)((int)dyn_page[0] + 5) = 4;
      CommonUiRefresh();
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  return;
}


