/* 0001048c init_module */

undefined4 init_module(void)

{
  int iVar1;
  char *pcVar2;
  
  DAT_00010c44 = 0x6200000;
  iVar1 = register_chrdev_region(0x6200000,1,"gpio_ir");
  if (iVar1 < 0) {
    pcVar2 = "##register_chrdev_region:failed##\n";
  }
  else {
    cdev_init(&DAT_00010c00,&PTR___this_module_00010990);
    DAT_00010c24 = &__this_module;
    iVar1 = cdev_add(&DAT_00010c00,DAT_00010c44,1);
    if (iVar1 != 0) {
      pcVar2 = "##cdev_add:Error %d adding cdev\n##";
LAB_00010514:
      printk(pcVar2,iVar1);
      return 0xffffffff;
    }
    DAT_00010c40 = __class_create(&__this_module,"rm_gpio_ir",0x10000);
    if (DAT_00010c40 < 0xfffff001) {
      device_create(DAT_00010c40,0,DAT_00010c44,0,"rm_gpio_ir");
      DAT_00010c80 = 2;
      DAT_00010c3c = DAT_00010a50;
      if (DAT_00010a50 == -1) {
        DAT_00010c3c = 4;
      }
      iVar1 = gpio_request(DAT_00010c3c,"gpio_ir_in");
      if (iVar1 < 0) {
        pcVar2 = "###gpio_request ERROR: can\'t request %d pin for input###\n";
        iVar1 = DAT_00010c3c;
        goto LAB_00010514;
      }
      gpio_direction_input(DAT_00010c3c);
      iVar1 = __kfifo_alloc(&DAT_00010c88,0x20,1,0xd0);
      if (iVar1 == 0) {
        printk("**gpio_ir_in_pin:%d**\n",DAT_00010c3c);
        hrtimer_init(&DAT_00010c50,1,1);
        DAT_00010c70 = FUN_00010164;
        printk("**gpio_ir module initiation OK**\n");
        return 0;
      }
      pcVar2 = "###kfifo_alloc ir_rcv_fifo ERROR###\n";
    }
    else {
      pcVar2 = "###class_create:failed to create class!###\n";
    }
  }
  printk(pcVar2);
  return 0xffffffff;
}


