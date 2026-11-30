/* 0041ad6c ui_page_max_speed_17mm_cb (was FUN_0041ad6c) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_speed_17mm_cb(int page) __asm__("FUN_0041ad6c");
void ui_page_max_speed_17mm_cb(int page) /* page: 17mm max speed page */

{
  int event_pending; /* pending event flag */
  undefined4 speed_f; /* speed threshold as float */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    speed_f = __floatsisf((int)(short)(&k_shooter_max_speed_17mm_table)[*(byte *)(page + 4) - 1]);
    Shooter_SetSpeedThreshold(0,speed_f);
    UiTips(page,TIPS_SETTING_MAX_SPEED_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


