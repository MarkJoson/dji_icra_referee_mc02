/* 00432948 oled_show_stringf */

void oled_show_stringf(uint x_start,uint page_y,uint glyph_size,undefined1 invert,char *fmt,
                      undefined4 fmt_args)

{
  uint x_cursor;
  uint x_pos;
  byte *p_char;
  unsigned char __pad16[16]; unsigned char __frame[270];
#define text_buf (*( byte (*)[127] )( __frame + 0 ))
#define text_end (*( undefined1 * )( __frame + 127 ))

  undefined1 *p_args;
  
  glyph_size = glyph_size & 0xff;
  page_y = page_y & 0xff;
  p_args = (undefined1 *)&fmt_args;
  x_cursor = (x_start & 0xff) + 2;
  vsnprintf((char *)text_buf,0x80,fmt,p_args);
  text_end = 0;
  p_char = text_buf;
  while( true ) {
    x_pos = x_cursor & 0xff;
    if (0x5e < *p_char - 0x20) break;
    if ((int)(0x80 - (glyph_size >> 1)) < (int)x_pos) {
      page_y = page_y + glyph_size & 0xff;
      x_pos = 0;
    }
    if ((int)(0x40 - glyph_size) < (int)page_y) {
      page_y = 0;
      x_pos = 0;
    }
    x_cursor = x_pos + (glyph_size >> 1);
    oled_show_char(0,x_pos,page_y,(uint)*p_char,glyph_size,invert);
    p_char = p_char + 1;
  }
  return;
}


