/* 00419be4 ui_page_read_version_list_cb (was FUN_00419be4) */
#define k_ui_version_table_count 0x10
#define k_fw_version_damaged 0xffffffff
void ui_page_read_version_list_cb(int page) __asm__("FUN_00419be4");
void ui_page_read_version_list_cb(int page) /* page: read version list page */

{
  int table_off; /* version table byte offset */
  char *param0;
  uint ver_word; /* module version word */
  int param2;
  uint line_count; /* version line count */
  
  param2 = 0;
  line_count = 0;
  table_off = 0;
  do {
    ver_word = *(uint *)((int)&g_ui_read_version_table + table_off);
    if (ver_word != 0) {
      param0 = *(char **)(page + (line_count + 4) * 4 + 4);
      if (ver_word == k_fw_version_damaged) {
        sprintf(param0,"Module%d: Firmware Damaged",param2);
      }
      else {
        sprintf(param0,"Module%d: %d.%d.%d.%d",param2,ver_word >> 0x18,ver_word >> k_ui_version_table_count & 0xff,
                ver_word >> 8 & 0xff,ver_word & 0xff);
      }
      line_count = line_count + 1 & 0xffff;
    }
    param2 = param2 + 1;
    table_off = param2 * 4;
  } while (param2 != k_ui_version_table_count);
  *(char *)(page + 5) = (char)line_count;
  CommonUiRefresh(page);
  if (line_count == 0) {
    UiTips(page,TIPS_MODULE_NOT_FOUND,5000,1);
                    /* WARNING: Could not recover jumptable at 0x00419cfc. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(page + 0x1a4))(page);
    return;
  }
  return;
}


