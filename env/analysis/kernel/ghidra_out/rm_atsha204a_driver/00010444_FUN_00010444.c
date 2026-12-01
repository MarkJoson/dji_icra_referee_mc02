/* 00010444 FUN_00010444 */

undefined4 FUN_00010444(undefined4 param_1,int param_2)

{
  undefined4 uVar1;
  
  if (param_2 == -0x7ffb94ff) {
    gpio_set_value(1,0);
    __udelay(0x50);
    gpio_set_value(1,1);
    uVar1 = 0;
  }
  else {
    printk("bad arg,in the default!!\n");
    uVar1 = 0xffffffea;
  }
  return uVar1;
}


