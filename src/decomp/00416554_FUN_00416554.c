/* 00416554 ui_page_developer_option_cb (was FUN_00416554) */
#define k_ui_event_short_enter 4
#define k_ui_event_refresh_req 0x10
void ui_page_developer_option_cb(undefined4 page) __asm__("FUN_00416554");
void ui_page_developer_option_cb(undefined4 page) /* page: page object */

{
  int event_pending; /* pending event flag */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  CommonUiRefresh(page);
  return;
}


