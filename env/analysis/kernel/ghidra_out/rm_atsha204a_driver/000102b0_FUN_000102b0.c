/* 000102b0 FUN_000102b0 */

uint FUN_000102b0(void)

{
  int iVar1;
  uint uVar2;
  char cVar3;
  
  gpio_set_value(1,1);
  uVar2 = 0;
  for (cVar3 = '\b'; cVar3 != '\0'; cVar3 = cVar3 + -1) {
    __udelay(1);
    gpio_set_value(0,0);
    __udelay(5);
    gpio_set_value(0,1);
    __udelay(2);
    uVar2 = (uVar2 & 0x7f) << 1;
    iVar1 = gpio_get_value(1);
    if (iVar1 != 0) {
      uVar2 = uVar2 | 1;
    }
    __udelay(2);
  }
  gpio_set_value(0,0);
  __udelay(2);
  return uVar2;
}


