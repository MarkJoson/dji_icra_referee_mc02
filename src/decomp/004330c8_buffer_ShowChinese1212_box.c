/* 004330c8 buffer_ShowChinese1212_box */

void buffer_ShowChinese1212_box
               (undefined1 layer,char page_y,byte x_start,uint box_y0,byte box_x0,byte box_h,
               byte box_w,char invert,byte *glyph_ptr)

{
  uint glyph_offset;
  uint x_pos;
  int x_cur;
  char pixel_on;
  uint bit_idx;
  char glyph_bits;
  uint x_base;
  int row_idx;
  int page_y_cur;
  
  page_y_cur = (int)page_y;
  glyph_offset = ((*glyph_ptr + 0x50 & 0xff) * 0x5e + (glyph_ptr[1] - 0xa1)) * 0x18;
  if ((glyph_offset < 0x40001) && (glyph_offset <= CHINESE1212_LIB_SIZE - 0x18U)) {
    row_idx = 0;
    x_pos = (int)(char)x_start;
    do {
      x_base = x_pos & 0xff;
      glyph_bits = (&chinese1212)[row_idx + glyph_offset];
      bit_idx = 0;
      do {
        x_pos = (bit_idx & 0xff) + x_base;
        x_cur = (int)(char)x_pos;
        if ((((page_y_cur <= (int)((box_y0 & 0xff) + (uint)box_h)) &&
             (x_cur <= (int)((uint)box_x0 + (uint)box_w))) && ((int)(box_y0 & 0xff) <= page_y_cur))
           && ((((int)(uint)box_x0 <= x_cur && (-1 < page_y_cur)) && ((x_pos & 0xff) < 0x40)))) {
          pixel_on = invert;
          if (glyph_bits < '\0') {
            pixel_on = invert == '\0';
          }
          oled_draw_point(layer,page_y_cur,x_cur,pixel_on);
        }
        x_pos = (int)(((bit_idx & 0xff) + x_base + 1) * 0x1000000) >> 0x18;
        glyph_bits = glyph_bits << 1;
        if (x_pos - x_start == 0xc) {
          page_y_cur = (page_y_cur + 1) * 0x1000000 >> 0x18;
          x_pos = (int)(char)x_start;
          break;
        }
        bit_idx = bit_idx + 1;
      } while (bit_idx != 8);
      row_idx = row_idx + 1;
    } while (row_idx != 0x18);
  }
  return;
}


