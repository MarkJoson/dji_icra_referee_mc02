/* 00010010 FUN_00010010 */

void FUN_00010010(void)

{
  gpio_set_value(1,1);
  __udelay(1);
  gpio_set_value(0,1);
  __udelay(5);
  gpio_set_value(1,0);
  __udelay(4);
  gpio_set_value(0,0);
  __udelay(2);
  return;
}


