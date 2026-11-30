/* 00431f58 oled_refresh */

void oled_refresh(void)

{
  if (DAT_0048a2c0 == -1) {
    return;
  }
  write(DAT_0048a2c0,&DAT_00492760,0x400);
  return;
}


