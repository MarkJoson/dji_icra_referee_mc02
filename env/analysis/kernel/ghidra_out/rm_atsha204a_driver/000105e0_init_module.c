/* 000105e0 init_module */

undefined4 init_module(void)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 *puVar3;
  
  printk("hello,rm_atsha204a\n");
  devnum = DAT_00010900 << 0x14 | DAT_000108fc;
  if (DAT_00010900 == 0) {
    iVar1 = alloc_chrdev_region(&devnum,0,1,"rm_atsha204a");
    DAT_00010900 = devnum >> 0x14;
  }
  else {
    iVar1 = register_chrdev_region(devnum,1,"rm_atsha204a");
  }
  if (iVar1 == 0) {
    DAT_00010900 = devnum >> 0x14;
    DAT_000108fc = devnum & 0xfffff;
    printk("major = %d; minor = %d\n");
  }
  cdev_init(&DAT_00010a78,&PTR___this_module_00010890);
  uVar2 = cdev_add(&DAT_00010a78,devnum,1);
  DAT_00010a74 = __class_create(&__this_module,"rm_atsha204a",0x10000);
  if (DAT_00010a74 < 0xfffff001) {
    device_create(DAT_00010a74,0,DAT_00010900 << 0x14 | DAT_000108fc,0,"rm_atsha204a");
    printk("rm_atsha204a initialized.\n");
    FUN_0001049c(1);
    for (puVar3 = &DAT_00010914; puVar3 != (undefined4 *)0x1092c; puVar3 = puVar3 + 3) {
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


