/* 00433304 buffer_rendeText */

void buffer_rendeText(undefined1 layer,char x_start,undefined1 page_y,char invert,byte len,
                     int str_ptr)

{
  uint x_pos;
  uint ch;
  int char_idx;
  
  char_idx = 0;
  while (char_idx < (int)(uint)len) {
    ch = (uint)*(byte *)(str_ptr + char_idx);
    x_pos = char_idx * 6 + (int)x_start;
    if (ch - 0x20 < 0x5e) {
      oled_show_char(layer,x_pos & 0xff,page_y,ch,0xc,invert);
      char_idx = char_idx + 1;
    }
    else {
      buffer_ShowChinese1212
                (layer,(int)(x_pos * 0x1000000) >> 0x18,(int)invert,page_y,
                 (byte *)(str_ptr + char_idx));
      char_idx = char_idx + 2;
    }
  }
  return;
}


