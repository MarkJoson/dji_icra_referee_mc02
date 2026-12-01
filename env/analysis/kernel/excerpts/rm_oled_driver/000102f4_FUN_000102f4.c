/* 000102f4 FUN_000102f4 */

void FUN_000102f4(void)

{
  int iVar1;
  
  gpio_set_value(1,1);
  gpio_set_value(3,0);
  for (iVar1 = 600; iVar1 != 0; iVar1 = iVar1 + -1) {
    __udelay(1000);
  }
  gpio_set_value(3,1);
  OLED_WriteByte(0xae,0);
  OLED_WriteByte(0,0);
  OLED_WriteByte(0x10,0);
  OLED_WriteByte(0x40,0);
  OLED_WriteByte(0x81,0);
  OLED_WriteByte(0xcf,0);
  OLED_WriteByte(0xa1,0);
  OLED_WriteByte(200,0);
  OLED_WriteByte(0xa6,0);
  OLED_WriteByte(0xa8,0);
  OLED_WriteByte(0x3f,0);
  OLED_WriteByte(0xd3,0);
  OLED_WriteByte(0,0);
  OLED_WriteByte(0xd5,0);
  OLED_WriteByte(0x80,0);
  OLED_WriteByte(0xd9,0);
  OLED_WriteByte(0xf1,0);
  OLED_WriteByte(0xda,0);
  OLED_WriteByte(0x12,0);
  OLED_WriteByte(0xdb,0);
  OLED_WriteByte(0x40,0);
  OLED_WriteByte(0x20,0);
  OLED_WriteByte(2,0);
  OLED_WriteByte(0x8d,0);
  OLED_WriteByte(0x14,0);
  OLED_WriteByte(0xa4,0);
  OLED_WriteByte(0xa6,0);
  OLED_WriteByte(0xaf,0);
  OLED_WriteByte(0xaf,0);
  OLED_Clear(0);
  OLED_WriteByte(0xb0,0);
  OLED_WriteByte(0x10,0);
  OLED_WriteByte(2,0);
  return;
}


