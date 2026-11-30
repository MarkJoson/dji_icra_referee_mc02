/* 004187a4 menu_get_buff_info_handle */

#define k_ui_buff_info_text_size 0x80
#define k_ui_buff_info_max_len 0x7f
void menu_get_buff_info_handle(undefined4 ctx,int packet) /* ctx: unused, packet: buff info packet */

{
  int text_len; /* text length/write position */
  int written; /* snprintf return value */
  undefined1 *suffix_fmt; /* suffix format string */
  int param3;
  char item_buf [15]; /* copied buff item string */
  unsigned char __pad16[16]; unsigned char __frame[16];
#define str_terminator (*( undefined1 * )( __frame + 0 )) /* nul terminator after memcpy */
  text_len = snprintf(&g_ui_buff_info_text,k_ui_buff_info_text_size,REAL_TIME_PAGE_BUFF_INFO_FMT,(uint)*(byte *)(packet + 0xf),
                   &k_ui_buff_info_empty_str);
  param3 = 0;
  if (*(char *)(packet + 0xf) == '\0') {
    suffix_fmt = REAL_TIME_PAGE_BUFF_INFO_NONE;
  }
  else {
    while (param3 < (int)(uint)*(byte *)(packet + 0xf)) {
      memcpy(item_buf,(void *)(packet + param3 * 0x10 + 0x10),0x10);
      param3 = param3 + 1;
      str_terminator = 0;
      written = snprintf(&g_ui_buff_info_text + text_len,k_ui_buff_info_text_size - text_len,"%d.%s ",param3,item_buf);
      if ((written < 0) || (text_len = text_len + written, k_ui_buff_info_max_len < text_len)) break;
    }
    if (k_ui_buff_info_max_len < text_len) {
      g_ui_buff_info_dirty = 1;
      return;
    }
    suffix_fmt = "   ";
  }
  snprintf(&g_ui_buff_info_text + text_len,k_ui_buff_info_text_size - text_len,suffix_fmt);
  g_ui_buff_info_dirty = 1;
  return;
}


