/* 00432cb0 oled_show_text */

/* WARNING: Removing unreachable block (ram,0x00432d00) */

void oled_show_text(uint x_start,undefined4 reserved,uint width,uint height,byte line_gap,
                   char *str)

{
  size_t str_len;
  uint line_idx;
  uint y_pos;
  uint y_cur;
  uint chars_per_line;
  uint line_count;
  
  x_start = x_start & 0xff;
  str_len = strlen(str);
  chars_per_line = (width & 0xff) / 6;
  line_count = (str_len & 0xff) / chars_per_line;
  if (chars_per_line == 0) {
    trap(0x1c00);
  }
  if ((str_len & 0xff) % chars_per_line != 0) {
    line_count = line_count + 1 & 0xff;
  }
  if (line_count == 1) {
    x_start = x_start + (int)((width & 0xff) + (str_len & 0xff) * -6) / 2 & 0xff;
  }
  y_pos = (int)((height & 0xff) + (line_count - 1) * (-0xc - (uint)line_gap) + -0xc) / 2;
  for (line_idx = 0; y_cur = y_pos & 0xff, line_idx != line_count; line_idx = line_idx + 1 & 0xff) {
    y_pos = y_cur + (line_gap + 0xc & 0xff);
    show_text(chars_per_line,x_start,y_cur,str);
    str = str + chars_per_line;
  }
  return;
}


