/* 00010538 rm_atsha204a_exit */

void rm_atsha204a_exit(void)

{
  gpio_free(DAT_00010914);
  gpio_free(DAT_00010920);
  FUN_0001049c(0);
  printk("goodbye,rm_atsha204a\n");
  device_destroy(DAT_00010a74,DAT_00010900 << 0x14 | DAT_000108fc);
  class_destroy(DAT_00010a74);
  cdev_del(&DAT_00010a78);
  unregister_chrdev_region(DAT_00010900 << 0x14 | DAT_000108fc,1);
  return;
}


