/* 004192a0 ui_page_special_mode_cb (was FUN_004192a0) */
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
void ui_page_special_mode_cb(int page) __asm__("FUN_004192a0");
void ui_page_special_mode_cb(int page) /* page: special mode page */

{
  int event_pending; /* pending event flag */
  undefined4 work_mode; /* work mode id */
  
  event_pending = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (event_pending != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) goto LAB_0041937c;
  UiTips(page,*(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4),1000,1);
  switch(*(char *)(page + 4) + -1) {
  case '\0':
    work_mode = 1;
    break;
  case '\x01':
    work_mode = 2;
    break;
  case '\x02':
    work_mode = 3;
    break;
  case '\x03':
    work_mode = 4;
    break;
  case '\x04':
    work_mode = 5;
    break;
  default:
    goto switchD_0041933c_default;
  }
  prepare_work_mode(work_mode);
switchD_0041933c_default:
  UiPageCleanEvent(page,k_ui_event_short_enter);
LAB_0041937c:
  CommonUiRefresh(page);
  return;
}


