/* 00431df0 key_init */

void key_init(void)

{
  gpio_export(0xe);
  gpio_export(0x10);
  gpio_export(0xb);
  gpio_export(0xc);
  gpio_direction(0xe,0);
  gpio_direction(0x10,0);
  gpio_direction(0xb,0);
  gpio_direction(0xc,0);
  return;
}


