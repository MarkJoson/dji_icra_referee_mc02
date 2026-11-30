/* 00431f00 oled_clear_ll */

void oled_clear_ll(char fill_on)

{
  if (g_oled_fd == -1) {
    return;
  }
  memset(&g_oled_ll_frame_buf,-(uint)(fill_on != '\0') & 0xff,0x400);
  return;
}


