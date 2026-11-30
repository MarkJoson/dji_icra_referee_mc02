/* 00432dfc oled_init */

int oled_init(void)

{
  if (DAT_0048a2c0 < 0) {
    DAT_0048a2c0 = open("/dev/rm_oled",2);
  }
  if (-1 < DAT_0048a2c0) {
    ioctl(DAT_0048a2c0,0x20006b00);
    oled_clear_ll(0);
  }
  return DAT_0048a2c0;
}


