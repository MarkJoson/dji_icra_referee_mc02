/* 00010070 FUN_00010070 */

void FUN_00010070(int param_1)

{
  gpio_set_value(1,param_1 != 0);
  __udelay(3);
  gpio_set_value(0,1);
  __udelay(4);
  gpio_set_value(0,0);
  __udelay(2);
  return;
}


