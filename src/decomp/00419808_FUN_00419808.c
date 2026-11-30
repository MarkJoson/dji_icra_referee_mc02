/* 00419808 ui_page_robot_id_red_cb (was FUN_00419808) */
#define k_ui_event_short_enter 4
void ui_page_robot_id_red_cb(int page) __asm__("FUN_00419808");
void ui_page_robot_id_red_cb(int page) /* page: robot id (red) page */

{
  undefined1 robot_id; /* selected robot id */
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    robot_id = *(undefined1 *)(page + 4);
    UiTips(page,TIPS_REBOOT,1,0);
    sysparam_set_robotid(robot_id);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


