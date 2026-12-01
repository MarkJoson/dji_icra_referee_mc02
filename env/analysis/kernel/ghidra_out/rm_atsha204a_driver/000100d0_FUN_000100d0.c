/* 000100d0 FUN_000100d0 */

void FUN_000100d0(void)

{
  gpio_set_value(1,0);
  __udelay(1);
  gpio_set_value(0,1);
  __udelay(4);
  gpio_set_value(1,1);
  __udelay(4);
  return;
}


