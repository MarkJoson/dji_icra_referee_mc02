/* 00431f80 oled_refresh_ll */

void oled_refresh_ll(void)

{
  if (g_oled_fd == -1) {
    return;
  }
  write(g_oled_fd,&g_oled_ll_frame_buf,0x400);
  return;
}


