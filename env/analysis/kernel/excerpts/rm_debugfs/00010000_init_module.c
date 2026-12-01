/* 00010000 init_module */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 init_module(void)

{
  printk("rm_debugfs module init\n");
  rm_debugfs_root = debugfs_create_dir("rm_debugfs",0);
  reg_dir = debugfs_create_dir(&_LC2,rm_debugfs_root);
  host_mode = ((*(uint *)(_ath79_reset_base + 0xb0) ^ 0x80) & 0xff) >> 7;
  debugfs_create_u32("host_mode",0x100,reg_dir,&host_mode);
  printk("host_mode:%d\n",host_mode);
  return 0;
}


