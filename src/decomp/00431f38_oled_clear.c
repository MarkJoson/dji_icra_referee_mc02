/* 00431f38 oled_clear */

void oled_clear(char fill_on)

{
  memset(&g_oled_frame_buf,-(uint)(fill_on != '\0') & 0xff,0x400);
  return;
}


