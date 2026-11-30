/* 00432050 oled_clear_frame */

void oled_clear_frame(byte x0,byte y0,byte x1,byte y1,undefined1 draw_mode)

{
  byte y_coord;
  
  for (; y_coord = y0, x0 <= x1; x0 = x0 + 1) {
    for (; y_coord <= y1; y_coord = y_coord + 1) {
      oled_draw_point(0,x0,y_coord,draw_mode);
    }
  }
  return;
}


