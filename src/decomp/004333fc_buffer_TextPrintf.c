/* 004333fc buffer_TextPrintf */

void buffer_TextPrintf(char layer,uint x_start,byte page_y,undefined1 invert,char *fmt,
                      undefined4 fmt_args)

{
  uint fmt_len;
  uint x_pos;
  uint ch;
  int char_idx;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define text_buf (*( byte (*)[128] )( __frame + 0 ))
  undefined1 *p_args;
  
  if (page_y < 0xc) {
    page_y = 0;
  }
  else if (page_y < 0x18) {
    page_y = 0xd;
  }
  else if (page_y < 0x24) {
    page_y = 0x1a;
  }
  else if (page_y < 0x30) {
    page_y = 0x27;
  }
  else if (page_y < 0x3c) {
    page_y = 0x34;
  }
  memset(text_buf,0,0x80);
  p_args = (undefined1 *)&fmt_args;
  fmt_len = vsnprintf((char *)text_buf,0x80,fmt,p_args);
  char_idx = 0;
  while (char_idx < (int)(fmt_len & 0xff)) {
    ch = (uint)text_buf[char_idx];
    x_pos = (x_start & 0xff) + char_idx * 6;
    if (ch - 0x20 < 0x5e) {
      oled_show_char(layer,x_pos & 0xff,page_y,ch,0xc,invert);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212
                (layer,(int)(x_pos * 0x1000000) >> 0x18,(int)(char)page_y,invert,
                 text_buf + char_idx);
      char_idx = char_idx + 2;
    }
  }
  if (layer == '\x01') {
    oled_refresh_ll();
  }
  return;
}


