/* 00432050 oled_clear_frame */

void oled_clear_frame(byte param_1,byte param_2,byte param_3,byte param_4,undefined1 param_5)

{
  byte bVar1;
  
  for (; bVar1 = param_2, param_1 <= param_3; param_1 = param_1 + 1) {
    for (; bVar1 <= param_4; bVar1 = bVar1 + 1) {
      oled_draw_point(0,param_1,bVar1,param_5);
    }
  }
  return;
}


