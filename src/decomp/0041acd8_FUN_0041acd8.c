/* 0041acd8 ui_page_max_speed_42mm_cb (was FUN_0041acd8) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_speed_42mm_cb(int page) __asm__("FUN_0041acd8");
void ui_page_max_speed_42mm_cb(int page) /* page: 42mm max speed page */

{
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Shooter_SetSpeedThreshold(1,(&k_shooter_max_speed_42mm_table)[*(byte *)(page + 4) - 1]);
    UiTips(page,TIPS_SETTING_MAX_SPEED_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


