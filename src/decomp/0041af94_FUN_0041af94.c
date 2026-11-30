/* 0041af94 ui_page_robot_type_setup_cb (was FUN_0041af94) */
#define k_ui_robot_type_count 0xc
#define k_ui_fun_mask_clear_base_shield 0xfffffff7
#define k_ui_event_short_enter 4
void ui_page_robot_type_setup_cb(int page) __asm__("FUN_0041af94");
void ui_page_robot_type_setup_cb(int page) /* page: robot type setup page */

{
  int event_pending; /* pending event flag */
  uint idx_tmp; /* selected index/mask */
  uint robot_type; /* robot type id */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  idx_tmp = *(byte *)(page + 4) - 1 & 0xff;
  robot_type = 0;
  if (idx_tmp < k_ui_robot_type_count) {
    robot_type = (uint)*(byte *)((int)&k_ui_robot_type_select_map + idx_tmp);
  }
  UiTips(page,TIPS_REBOOT,1,0);
  if (2 < robot_type - 1) {
    idx_tmp = sysparam_get_fun_mask();
    sysparam_set_fun_mask(idx_tmp & k_ui_fun_mask_clear_base_shield);
  }
  sysparam_set_robottype(robot_type);
  sysparam_save();
  WIFI_ConnToSsidType(0);
  UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
  if (getenv("RM_STAY") == (char *)0x0) exit(0);
}


