/* 00432760 oled_printf_ll */

void oled_printf_ll(uint x_start,uint page_y,uint glyph_size,char *fmt,undefined4 fmt_args)

{
  size_t fmt_len;
  byte line_len;
  uint half_width;
  int pad_off;
  byte *p_line_len;
  uint x_pos;
  uint char_idx;
  
  glyph_size = glyph_size & 0xff;
  page_y = page_y & 0xff;
  if (glyph_size == 0xc) {
    p_oled_line_len_tab_ptr = &g_oled_line_len_tab_12;
  }
  else {
    if (glyph_size != 0x10) {
      return;
    }
    p_oled_line_len_tab_ptr = &g_oled_line_len_tab_16;
  }
  vsprintf(&g_oled_printf_buf,fmt,&fmt_args);
  fmt_len = strlen(&g_oled_printf_buf);
  if (glyph_size == 0) {
    trap(0x1c00);
  }
  pad_off = 0;
  p_line_len = p_oled_line_len_tab_ptr + page_y / glyph_size;
  while( true ) {
    half_width = (fmt_len & 0xff) + pad_off & 0xff;
    pad_off = pad_off + 1;
    if (*p_line_len <= half_width) break;
    (&g_oled_printf_buf)[half_width] = 0x20;
  }
  (&g_oled_printf_buf)[half_width] = 0;
  half_width = glyph_size >> 1;
  if (half_width == 0) {
    trap(0x1c00);
  }
  line_len = (byte)fmt_len;
  if (0x80 / half_width < (fmt_len & 0xff)) {
    line_len = (byte)(0x80 / half_width);
  }
  *p_line_len = line_len;
  char_idx = 0;
  while( true ) {
    x_pos = x_start & 0xff;
    if (0x5e < (byte)((&g_oled_printf_buf)[char_idx] - 0x20)) break;
    if ((int)(0x80 - half_width) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
      oled_clear_ll(0);
    }
    x_start = x_pos + half_width;
    oled_show_char(1,x_pos,page_y,(&g_oled_printf_buf)[char_idx],glyph_size,0);
    char_idx = char_idx + 1 & 0xff;
  }
  write(g_oled_fd,&g_oled_ll_frame_buf,0x400);
  return;
}


