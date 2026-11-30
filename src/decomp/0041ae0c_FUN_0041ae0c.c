/* 0041ae0c ui_page_max_power_cb (was FUN_0041ae0c) */
#define k_ui_event_enter_mask 0xc
void ui_page_max_power_cb(int page) __asm__("FUN_0041ae0c");
void ui_page_max_power_cb(int page) /* page: max power page */

{
  undefined2 power_threshold; /* selected power threshold */
  int event_pending; /* pending event flag */
  undefined1 *p_power_limit; /* power limit value pointer */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_enter_mask);
  if (event_pending == 0) {
    return;
  }
  if (*(byte *)(page + 4) != 0) {
    Power_SetThreshold((int)(short)(&k_power_max_threshold_table)[*(byte *)(page + 4) - 1]);
    p_power_limit = (undefined1 *)RobotCfgTab_GetPowerLimit();
    power_threshold = (&k_power_max_threshold_table)[*(byte *)(page + 4) - 1];
    *p_power_limit = (char)((ushort)power_threshold >> 8);
    p_power_limit[1] = (char)power_threshold;
    UiTips(page,TIPS_SETTING_MAX_POWER_SUCCESS,1000,1);
  }
  UiPageCleanEvent(page,k_ui_event_enter_mask);
  return;
}


