/* 00432274 oled_show_char_box */

void oled_show_char_box(undefined1 layer,uint page_y,uint x_start,uint box_y0,byte box_x0,
                       byte box_h,byte box_w,byte ch,byte glyph_size,char invert)

{
  undefined1 *p_glyph;
  uint glyph_idx;
  uint x_cur;
  char pixel_on;
  uint glyph_size_i;
  uint bit_idx;
  uint glyph_bits;
  int row_idx;
  uint x_pos;
  
  glyph_size_i = (uint)glyph_size;
  x_start = x_start & 0xff;
  glyph_idx = ch - 0x20 & 0xff;
  page_y = page_y & 0xff;
  row_idx = 0;
  x_pos = x_start;
  do {
    if ((int)(((uint)(glyph_size >> 3) + (uint)((glyph_size & 7) != 0)) * (uint)(glyph_size >> 1) * 0x1000000
             ) >> 0x18 <= (int)(short)row_idx) {
      return;
    }
    if (glyph_size_i == 0xc) {
      p_glyph = asc2_1206 + glyph_idx * 0xc;
    }
    else {
      if (glyph_size_i != 0x10) {
        return;
      }
      p_glyph = asc2_1608 + glyph_idx * 0x10;
    }
    glyph_bits = (uint)(byte)p_glyph[row_idx];
    bit_idx = 0;
    do {
      x_cur = (bit_idx & 0xff) + x_pos & 0xff;
      if ((((page_y <= (box_y0 & 0xff) + (uint)box_h) &&
           (x_cur <= (uint)box_x0 + (uint)box_w)) && ((box_y0 & 0xff) <= page_y)) &&
         (((box_x0 <= x_cur && (-1 < (char)page_y)) && (x_cur < 0x40)))) {
        pixel_on = invert;
        if ((glyph_bits & 0x80) != 0) {
          pixel_on = invert == '\0';
        }
        oled_draw_point(layer,page_y,x_cur,pixel_on);
      }
      x_cur = (x_pos + 1 & 0xff) + (bit_idx & 0xff) & 0xff;
      glyph_bits = (int)(glyph_bits << 0x11) >> 0x10;
      if (x_cur - x_start == glyph_size_i) {
        page_y = page_y + 1 & 0xff;
        x_cur = x_start;
        break;
      }
      bit_idx = (int)((bit_idx + 1) * 0x10000) >> 0x10;
    } while (bit_idx != 8);
    row_idx = row_idx + 1;
    x_pos = x_cur;
  } while( true );
}


