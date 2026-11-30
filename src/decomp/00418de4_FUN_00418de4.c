/* 00418de4 ui_page_module_error_list_cb (was FUN_00418de4) */
#define k_ui_module_count 0x21
#define k_ui_event_refresh 1
#define k_ui_event_short_enter 4
void ui_page_module_error_list_cb(int page) __asm__("FUN_00418de4");
void ui_page_module_error_list_cb(int page) /* page: module error list page */

{
  char errno_code; /* module errno */
  char *param2;
  int param3;
  undefined4 status_code; /* status code string */
  int module_id; /* module id/index */
  uint err_count; /* error module count */
  char *param0;
  undefined1 cur_module_id; /* module id under cursor */
  unsigned char __pad16[16]; unsigned char __frame[28];
#define error_ids_word0 (*( undefined4 * )( __frame + 0 )) /* error id buffer word 0 */
#define error_ids_word1 (*( undefined4 * )( __frame + 4 )) /* error id buffer word 1 */
#define error_ids_word2 (*( undefined4 * )( __frame + 8 )) /* error id buffer word 2 */
#define error_ids_word3 (*( undefined4 * )( __frame + 12 )) /* error id buffer word 3 */

  error_ids_word0 = 0;
  error_ids_word1 = 0;
  error_ids_word2 = 0;
  error_ids_word3 = 0;
  module_id = 0;
  err_count = 0;
  do {
    errno_code = module_state_errno_get(module_id);
    if ((byte)(errno_code - 1U) < 0xfe) {
      param0 = *(char **)(page + (err_count + 4) * 4 + 4);
      param2 = (char *)GetModuleNameStr(module_id);
      param3 = module_state_errno_get(module_id);
      sprintf(param0,"%s: %d",param2,param3);
      *(char *)((int)&error_ids_word0 + err_count) = (char)module_id;
      err_count = err_count + 1 & 0xffff;
    }
    module_id = module_id + 1;
  } while (module_id != k_ui_module_count);
  *(char *)(page + 5) = (char)err_count;
  UiPageSetEvent(page,k_ui_event_refresh);
  CommonUiRefresh(page);
  if (err_count == 0) {
    UiTips(page,TIPS_NOT_EXCEPT_MODULE,5000,1);
    (**(code **)(page + 0x1a4))(page);
  }
  module_id = UiPageGetEvent(page,k_ui_event_short_enter);
  if (module_id == 0) {
    return;
  }
  status_code = module_state_errno_get((&cur_module_id)[*(byte *)(page + 4)]);
  status_code = module_status_code_str_get(status_code);
  UiTips(page,status_code,10000,1);
  UiPageCleanEvent(page,k_ui_event_short_enter);
  return;
}


