/* 00418468 ui_page_rfid_digit_edit_cb (was FUN_00418468) */
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_rfid_digit_edit_cb(int page) __asm__("FUN_00418468");
void ui_page_rfid_digit_edit_cb(int page) /* page: rfid digit edit page */

{
  int tmp_i; /* event flag/digit index */
  
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    for (tmp_i = 0; tmp_i < (int)(uint)*(byte *)(page + 5); tmp_i = tmp_i + 1) {
      snprintf(*(char **)(page + tmp_i * 4 + 0x14),0x20,"%d",tmp_i);
    }
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i == 0) {
    CommonUiRefresh(page);
    return;
  }
  **(char **)(page + 0x10) = *(char *)(page + 4) + -1;
  UiPageCleanEvent(page,k_ui_event_short_enter);
  CommonDynamicShortPressEsc(page);
  return;
}


