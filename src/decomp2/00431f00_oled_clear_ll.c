/* 00431f00 oled_clear_ll */

void oled_clear_ll(char param_1)

{
  if (DAT_0048a2c0 == -1) {
    return;
  }
  memset(&DAT_00492360,-(uint)(param_1 != '\0') & 0xff,0x400);
  return;
}


