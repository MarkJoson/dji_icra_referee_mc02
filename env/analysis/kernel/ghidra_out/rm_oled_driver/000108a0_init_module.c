/* 000108a0 init_module */

undefined4 init_module(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  printk("hello,rm_oled\n");
  devnum = DAT_00011010 << 0x14 | DAT_0001100c;
  if (DAT_00011010 == 0) {
    iVar1 = alloc_chrdev_region(&devnum,0,1,"rm_oled");
    DAT_00011010 = devnum >> 0x14;
  }
  else {
    iVar1 = register_chrdev_region(devnum,1,"rm_oled");
  }
  if (iVar1 == 0) {
    DAT_00011010 = devnum >> 0x14;
    DAT_0001100c = devnum & 0xfffff;
    printk("major = %d; minor = %d\n");
  }
  cdev_init(&DAT_000111b8,&PTR___this_module_00010fa0);
  uVar2 = cdev_add(&DAT_000111b8,devnum,1);
  DAT_000111b4 = __class_create(&__this_module,"rm_oled",0x10000);
  if (DAT_000111b4 < 0xfffff001) {
    device_create(DAT_000111b4,0,DAT_00011010 << 0x14 | DAT_0001100c,0,"rm_oled");
    printk("rm_oled initialized.\n");
    FUN_000100ac(1);
    for (puVar3 = &DAT_00011024; puVar3 != (undefined4 *)0x11060; puVar3 = puVar3 + 3) {
      gpio_request(*puVar3,puVar3[-1]);
      gpio_direction_output(*puVar3,puVar3[1]);
      gpio_set_value(*puVar3,1);
    }
  }
  else {
    printk("Err: create class failed.\n");
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


