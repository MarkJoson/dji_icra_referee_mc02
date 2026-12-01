/* 00010044 FUN_00010044 */

undefined4 FUN_00010044(undefined4 param_1,uint param_2)

{
  char *pcVar1;
  
  printk("***%s***\n","gpio_ir_ioctl");
  if (param_2 == 0x20005300) {
    printk("***GPIO_IR_START_RCV***\n");
    if (DAT_00010c80 == 2) {
      DAT_00010c4c = 8000000;
      DAT_00010c48 = 0;
      DAT_00010c84 = 0;
      DAT_00010c80 = 0;
      hrtimer_start(&DAT_00010c50);
      return 0;
    }
    pcVar1 = "**IR receive already on!!**\n";
  }
  else {
    if (param_2 != 0x20005301) {
      printk("###Unknown command: magic 0x%02X, number %d###\n",(param_2 & 0xffff) >> 8,
             param_2 & 0xff);
      return 0xffffffea;
    }
    printk("**GPIO_IR_STOP_RCV**\n");
    if (DAT_00010c80 == 0) {
      DAT_00010c80 = 2;
      hrtimer_cancel(&DAT_00010c50);
      return 0;
    }
    pcVar1 = "**IR receive already off!!**\n";
  }
  printk(pcVar1);
  return 0;
}


