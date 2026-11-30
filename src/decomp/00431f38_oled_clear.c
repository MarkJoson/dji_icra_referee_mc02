/* 00431f38 oled_clear */

void oled_clear(char param_1)

{
  memset(&DAT_00492760,-(uint)(param_1 != '\0') & 0xff,0x400);
  return;
}


