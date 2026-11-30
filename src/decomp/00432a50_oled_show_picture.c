/* 00432a50 oled_show_picture */

void oled_show_picture(char page_y,uint x_start,ushort *pic,char invert)

{
  ushort pic_height;
  ushort pic_width;
  char pixel_on;
  int data_idx;
  char data_byte;
  uint x_next;
  uint x_pos;
  uint bit_idx;
  
  pic_height = pic[1];
  pic_width = *pic;
  x_start = x_start & 0xff;
  data_idx = 0;
  x_pos = x_start;
  do {
    if (data_idx == ((uint)(pic_height >> 3) + (uint)((pic_height & 7) != 0)) * (uint)pic_width) {
      return;
    }
    data_byte = *(char *)(*(int_u *)(pic + 2) + data_idx);
    bit_idx = 0;
    do {
      pixel_on = invert;
      if (data_byte < '\0') {
        pixel_on = invert == '\0';
      }
      oled_draw_point(0,page_y,(bit_idx & 0xff) + x_pos & 0xff,pixel_on);
      x_next = (x_pos + 1 & 0xff) + (bit_idx & 0xff) & 0xff;
      data_byte = data_byte << 1;
      if (x_next - x_start == (uint)pic[1]) {
        page_y = page_y + '\x01';
        x_next = x_start;
        break;
      }
      bit_idx = bit_idx + 1;
    } while (bit_idx != 8);
    data_idx = data_idx + 1;
    x_pos = x_next;
  } while( true );
}


