/* 004190d8 ui_page_coredump_cb (was FUN_004190d8) */
#define k_coredump_tips_ms 1000
#define k_ui_event_refresh_req 0x10
#define k_ui_event_short_enter 4
#define k_ui_event_refresh 1
void ui_page_coredump_cb(int page) __asm__("FUN_004190d8");
void ui_page_coredump_cb(int page) /* page: coredump page */

{
  char sel_index; /* selected line index */
  int tmp_i; /* event/enable flag scratch */
  undefined4 work_f; /* float scratch */
  undefined8 d_value; /* value promoted to double */
  undefined1 *p_label; /* line label string */
  unsigned char __pad16[16]; unsigned char __frame[68];
#define usage_float (*( undefined4 * )( __frame + 0 )) /* coredump usage float */
#define usage_int (*( undefined4 * )( __frame + 4 )) /* coredump usage int */

  tmp_i = UiPageGetEvent(page,k_ui_event_refresh_req);
  if (tmp_i != 0) {
    UiPageCleanEvent(page,k_ui_event_refresh_req);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_short_enter);
  if (tmp_i != 0) {
    sel_index = *(char *)(page + 4);
    if (sel_index == '\x02') {
      coredump_clear(page);
      UiTips(page,*(undefined4 *)(page + (*(byte *)(page + 4) + 3) * 4 + 4),k_coredump_tips_ms,1);
    }
    else if (sel_index == '\x03') {
      UiTips(page,*(undefined4 *)(page + 0x1c),k_coredump_tips_ms,1);
      coredump_test();
    }
    else if (sel_index == '\x01') {
      tmp_i = get_coredump_enable();
      set_coredump_enable(tmp_i == 0,1);
      UiPageSetEvent(page,k_ui_event_refresh);
    }
    UiPageCleanEvent(page,k_ui_event_short_enter);
  }
  tmp_i = UiPageGetEvent(page,k_ui_event_refresh);
  if (tmp_i != 0) {
    get_coredump_info(&usage_int,&usage_float);
    tmp_i = get_coredump_enable();
    CommonUiRefreshCheckBoxEx(page,tmp_i != 0,1);
    CommonUiRefresh(page);
    p_label = COREDUMP_PAGE_USEAGE;
    d_value = __extendsfdf2(usage_float);
    buffer_TextPrintf(0,0,0x24,0,p_label,usage_int,d_value);
    work_f = get_coredump_free_space();
    p_label = COREDUMP_PAGE_USEAGE2;
    work_f = __floatunsisf(work_f);
    work_f = __mulsf3(work_f,k_coredump_inv1024_f);
    work_f = __mulsf3(work_f,k_coredump_inv1024_f);
    d_value = __extendsfdf2(work_f);
    buffer_TextPrintf(0,0,0x30,0,p_label,usage_int,d_value);
    oled_refresh();
  }
  return;
}


