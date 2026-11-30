/* 00419780 ui_page_robot_id_blue_cb (was FUN_00419780) */
#define k_robot_id_blue_offset 'd'
#define k_ui_event_short_enter 4
void ui_page_robot_id_blue_cb(int page) __asm__("FUN_00419780");
void ui_page_robot_id_blue_cb(int page) /* page: robot id (blue) page */

{
  char sel_id; /* selected robot id digit */
  int event_pending; /* pending event flag */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending != 0) {
    sel_id = *(char *)(page + 4);
    UiTips(page,TIPS_REBOOT,1,0);
    sysparam_set_robotid(sel_id + k_robot_id_blue_offset);
    sysparam_save();
    WIFI_ConnToSsidType(0);
    UiPageCleanEvent(page,k_ui_event_short_enter);
                    /* WARNING: Subroutine does not return */
    exit(0);
  }
  return;
}


