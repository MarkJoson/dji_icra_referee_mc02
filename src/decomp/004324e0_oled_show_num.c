/* 004324e0 oled_show_num */

/* WARNING: Removing unreachable block (ram,0x00432598) */

void oled_show_num(char x_pos,undefined1 page_y,uint value,uint digits,byte glyph_size)

{
  bool started;
  uint digit_scale;
  uint dec_place;
  char draw_x;
  int glyph_ch;
  uint digit_idx;
  char space_x;
  int last_digit;
  
  digit_idx = 0;
  started = false;
  last_digit = (digits & 0xff) - 1;
  space_x = x_pos;
  do {
    if ((digits & 0xff) <= (digit_idx & 0xff)) {
      return;
    }
    dec_place = last_digit - (digit_idx & 0xff) & 0xff;
    digit_scale = 1;
    while (dec_place = dec_place - 1 & 0xff, dec_place != 0xff) {
      digit_scale = digit_scale * 10;
    }
    if ((digit_scale & 0xffff) == 0) {
      trap(0x1c00);
    }
    digit_scale = (value / (digit_scale & 0xffff)) % 10;
    if ((started) || (last_digit <= (int)digit_idx)) {
LAB_004325d8:
      glyph_ch = digit_scale + 0x30;
      draw_x = x_pos;
    }
    else {
      if (digit_scale != 0) {
        started = true;
        goto LAB_004325d8;
      }
      glyph_ch = 0x20;
      draw_x = space_x;
    }
    digit_idx = digit_idx + 1;
    oled_show_char(0,draw_x,page_y,glyph_ch,glyph_size,0);
    space_x = space_x + (glyph_size >> 1);
    x_pos = x_pos + (glyph_size >> 1);
  } while( true );
}


