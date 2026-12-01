/* 000107e8 rm_oled_exit */

void rm_oled_exit(void)

{
  undefined4 *puVar1;
  
  for (puVar1 = &DAT_00011024; puVar1 != (undefined4 *)0x11060; puVar1 = puVar1 + 3) {
    gpio_free(*puVar1);
  }
  FUN_000100ac(0);
  printk("goodbye,rm_oled\n");
  device_destroy(DAT_000111b4,DAT_00011010 << 0x14 | DAT_0001100c);
  class_destroy(DAT_000111b4);
  cdev_del(&DAT_000111b8);
  unregister_chrdev_region(DAT_00011010 << 0x14 | DAT_0001100c,1);
  return;
}


