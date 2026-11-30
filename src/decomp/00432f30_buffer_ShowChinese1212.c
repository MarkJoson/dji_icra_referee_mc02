/* 00432f30 buffer_ShowChinese1212 */

void buffer_ShowChinese1212(undefined1 layer,char page_y,byte x_start,char invert,byte *glyph_ptr)

{
  uint glyph_offset;
  char pixel_on;
  uint x_pos;
  int row_idx;
  char glyph_bits;
  int page_y_cur;
  int row_end_x;
  
  page_y_cur = (int)page_y;
  glyph_offset = ((*glyph_ptr + 0x50 & 0xff) * 0x5e + (glyph_ptr[1] - 0xa1)) * 0x18;
  if ((glyph_offset < 0x40001) && (glyph_offset <= CHINESE1212_LIB_SIZE - 0x18U)) {
    row_idx = 0;
    x_pos = (int)(char)x_start;
    do {
      row_end_x = x_pos + 8;
      glyph_bits = (&chinese1212)[row_idx + glyph_offset];
      do {
        if (-1 < page_y_cur) {
          pixel_on = invert;
          if (glyph_bits < '\0') {
            pixel_on = invert == '\0';
          }
          oled_draw_point(layer,page_y_cur,x_pos & 0xff,pixel_on);
        }
        x_pos = (int)((x_pos + 1) * 0x1000000) >> 0x18;
        glyph_bits = glyph_bits << 1;
        if (x_pos - x_start == 0xc) {
          page_y_cur = (page_y_cur + 1) * 0x1000000 >> 0x18;
          x_pos = (int)(char)x_start;
          break;
        }
      } while (x_pos != row_end_x * 0x1000000 >> 0x18);
      row_idx = row_idx + 1;
    } while (row_idx != 0x18);
  }
  return;
}


