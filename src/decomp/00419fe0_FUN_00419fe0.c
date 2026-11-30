/* 00419fe0 ui_page_language_setup_cb (was FUN_00419fe0) */
#define k_sysparam_fun_en_language 2
#define k_ui_event_short_enter 4
void ui_page_language_setup_cb(int page) __asm__("FUN_00419fe0");
void ui_page_language_setup_cb(int page) /* page: language setup page */

{
  int event_pending; /* pending event flag */
  undefined4 lang_idx; /* language index */
  
  CommonUiRefresh();
  event_pending = UiPageGetEvent(page,k_ui_event_short_enter);
  if (event_pending == 0) {
    return;
  }
  if (*(char *)(page + 4) == '\x01') {
    lang_idx = 0;
  }
  else {
    if (*(char *)(page + 4) != '\x02') goto LAB_0041a03c;
    lang_idx = 1;
  }
  sysparam_set_fun_en(k_sysparam_fun_en_language,lang_idx);
LAB_0041a03c:
  UiTips(page,TIPS_SETUP_SUCCESS,2,0);
  sleep(2);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  sysparam_save();
  lang_idx = sysparam_get_fun_en(k_sysparam_fun_en_language);
  language_update(lang_idx);
  return;
}


