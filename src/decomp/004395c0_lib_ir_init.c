/* 004395c0 lib_ir_init */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 lib_ir_init(void)

{
  undefined4 status;
  
  g_lib_ir_fd = 0xffffffff;
  strcpy(&k_lib_ir_dev_path,"/dev/rm_gpio_ir");
  g_lib_ir_fd = open(&k_lib_ir_dev_path,2);
  if (g_lib_ir_fd == -1) {
    printf("###open %s ERROR###\n",&k_lib_ir_dev_path);
    perror("###open###");
    status = 0xffffffff;
  }
  else {
    status = 0;
    ioctl(g_lib_ir_fd,0x20005300,0);
  }
  return status;
}


