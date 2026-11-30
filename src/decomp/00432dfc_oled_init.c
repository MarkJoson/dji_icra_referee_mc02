/* 00432dfc oled_init */

int oled_init(void)

{
  if (g_oled_fd < 0) {
    g_oled_fd = open("/dev/rm_oled",2);
  }
  if (-1 < g_oled_fd) {
    ioctl(g_oled_fd,0x20006b00);
    oled_clear_ll(0);
  }
  return g_oled_fd;
}


