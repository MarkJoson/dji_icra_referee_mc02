/* 00431fa8 oled_draw_point */

void oled_draw_point(char ll_layer,byte page_y,uint x_pos,char set_pixel)

{
  uint byte_col;
  byte *p_pixel_byte;
  undefined *p_frame_buf;
  byte bit_mask;
  
  if ((-1 < (char)page_y) && (byte_col = (x_pos & 0xff) >> 3, (x_pos & 0xff) < 0x40)) {
    bit_mask = (byte)(1 << (x_pos & 7));
    if (set_pixel == '\0') {
      if (ll_layer == '\0') {
        p_frame_buf = &g_oled_frame_buf;
      }
      else {
        p_frame_buf = &g_oled_ll_frame_buf;
      }
      p_pixel_byte = p_frame_buf + (uint)page_y * 8 + byte_col;
      bit_mask = ~bit_mask & *p_pixel_byte;
    }
    else {
      if (ll_layer == '\0') {
        p_frame_buf = &g_oled_frame_buf;
      }
      else {
        p_frame_buf = &g_oled_ll_frame_buf;
      }
      p_pixel_byte = p_frame_buf + (uint)page_y * 8 + byte_col;
      bit_mask = bit_mask | *p_pixel_byte;
    }
    *p_pixel_byte = bit_mask;
  }
  return;
}


