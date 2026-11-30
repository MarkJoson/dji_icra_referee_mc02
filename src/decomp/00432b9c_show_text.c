/* 00432b9c show_text */

void show_text(uint max_chars,uint x_start,undefined1 page_y,undefined4 fmt_args)

{
  uint fmt_len;
  int char_idx;
  uint limit_len;
  undefined4 va_arg0;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define text_buf (*( byte (*)[128] )( __frame + 0 ))
  undefined4 *p_args;
  
  va_arg0 = fmt_args;
  memset(text_buf,0,0x80);
  p_args = &va_arg0;
  fmt_len = vsnprintf((char *)text_buf,0x80,"%s",p_args);
  limit_len = fmt_len & 0xff;
  if ((max_chars & 0xff) < (fmt_len & 0xff)) {
    limit_len = max_chars & 0xff;
  }
  char_idx = 0;
  while (char_idx < (int)limit_len) {
    fmt_len = (uint)text_buf[char_idx];
    if (fmt_len - 0x20 < 0x5e) {
      oled_show_char(0,(x_start & 0xff) + char_idx * 6 & 0xff,page_y,fmt_len,0xc,0);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212(0,(x_start & 0xff) + char_idx * 6,page_y,0,text_buf + char_idx);
      char_idx = char_idx + 2;
    }
  }
  return;
}


