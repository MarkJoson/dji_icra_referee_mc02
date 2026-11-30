/* 004320e8 oled_show_char */

void oled_show_char(undefined1 layer,char page_y,uint start_x,int ch,byte glyph_size,
                   char invert)

{
  uint glyph_idx;
  undefined1 *p_glyph;
  char pixel_on;
  uint row_idx;
  uint x_pos;
  char glyph_bits;
  uint glyph_size_i;
  uint row_end_x;
  
  glyph_size_i = (uint)glyph_size;
  glyph_idx = ch - 0x20U & 0xff;
  start_x = start_x & 0xff;
  row_idx = 0;
  x_pos = start_x;
  do {
    if ((((uint)(glyph_size >> 3) + (uint)((glyph_size & 7) != 0)) * (uint)(glyph_size >> 1) & 0xff) <=
        (row_idx & 0xff)) {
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
    row_end_x = x_pos + 8;
    glyph_bits = p_glyph[row_idx];
    do {
      pixel_on = invert;
      if (glyph_bits < '\0') {
        pixel_on = invert == '\0';
      }
      oled_draw_point(layer,page_y,x_pos,pixel_on);
      x_pos = x_pos + 1 & 0xff;
      glyph_bits = glyph_bits << 1;
      if (x_pos - start_x == glyph_size_i) {
        page_y = page_y + '\x01';
        x_pos = start_x;
        break;
      }
    } while (x_pos != (row_end_x & 0xff));
    row_idx = row_idx + 1;
  } while( true );
}


