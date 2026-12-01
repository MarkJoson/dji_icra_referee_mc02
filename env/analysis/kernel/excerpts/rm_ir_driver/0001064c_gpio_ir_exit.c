/* 0001064c gpio_ir_exit */

void gpio_ir_exit(void)

{
  device_destroy(DAT_00010c40,DAT_00010c44);
  class_destroy(DAT_00010c40);
  cdev_del(&DAT_00010c00);
  unregister_chrdev_region(0x6200000,1);
  hrtimer_cancel(&DAT_00010c50);
  gpio_direction_input(DAT_00010c3c);
  gpio_free(DAT_00010c3c);
  __kfifo_free(&DAT_00010c88);
  printk("**gpio_ir module exit**\n");
  return;
}


