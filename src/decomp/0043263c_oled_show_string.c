/* 0043263c oled_show_string */

void oled_show_string(int x_start,uint page_y,byte *str,uint glyph_size,char invert)

{
  uint x_cursor;
  uint x_pos;
  uint half_width;
  
  glyph_size = glyph_size & 0xff;
  x_cursor = x_start + 2;
  half_width = glyph_size >> 1;
  page_y = page_y & 0xff;
  while( true ) {
    x_pos = x_cursor & 0xff;
    if (0x5e < *str - 0x20) break;
    if ((int)(0x80 - half_width) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
    }
    x_cursor = x_pos + half_width;
    oled_show_char(0,x_pos,page_y,(uint)*str,glyph_size,invert);
    str = str + 1;
  }
  if (invert == '\x01') {
    for (; (int)x_pos < (int)(0x80 - half_width); x_pos = x_pos + half_width & 0xff) {
      oled_show_char(0,x_pos,page_y,0x20,glyph_size,1);
    }
  }
  return;
}


