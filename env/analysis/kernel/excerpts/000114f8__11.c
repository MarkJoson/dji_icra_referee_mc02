/* 000114f8 _11 */

undefined4 _11(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = __register_chrdev(0x3f,0,0x100,&_LC9,&PTR___this_module_00013480);
  printk("dk_dev_init::status after register_chrdev(dk) = %d\n",uVar1);
  DAT_000136d0 = __class_create(__this_module,&_LC9,0x10000);
  uVar2 = 0;
  if (DAT_000136d0 < 0xfffff001) {
    device_create(DAT_000136d0,0,0x3f00000,0,&_LC11);
    uVar2 = uVar1;
  }
  return uVar2;
}


