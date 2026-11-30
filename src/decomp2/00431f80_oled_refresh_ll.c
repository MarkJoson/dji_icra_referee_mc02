/* 00431f80 oled_refresh_ll */

void oled_refresh_ll(void)

{
  if (DAT_0048a2c0 == -1) {
    return;
  }
  write(DAT_0048a2c0,&DAT_00492360,0x400);
  return;
}


