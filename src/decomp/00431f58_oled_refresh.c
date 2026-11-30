/* 00431f58 oled_refresh */

void oled_refresh(void)

{
  if (g_oled_fd == -1) {
    return;
  }
  write(g_oled_fd,&g_oled_frame_buf,0x400);
  return;
}


