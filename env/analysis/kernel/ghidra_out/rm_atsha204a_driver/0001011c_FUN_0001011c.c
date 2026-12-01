/* 0001011c FUN_0001011c */

void FUN_0001011c(char param_1)

{
  int iVar1;
  char cVar2;
  
  for (cVar2 = '\b'; cVar2 != '\0'; cVar2 = cVar2 + -1) {
    gpio_set_value(1,param_1 < '\0');
    __udelay(1);
    gpio_set_value(0,1);
    __udelay(4);
    param_1 = param_1 << 1;
    gpio_set_value(0,0);
  }
  __udelay(2);
  gpio_set_value(1,1);
  __udelay(2);
  gpio_set_value(0,1);
  __udelay(3);
  iVar1 = gpio_get_value(1);
  if (iVar1 == 0) {
    DAT_00010ab4 = 0;
    gpio_set_value(0,0);
    __udelay(2);
    return;
  }
  DAT_00010ab4 = 1;
  FUN_000100d0();
  return;
}


