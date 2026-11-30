/* 004394e0 lib_ir_recv_start */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 lib_ir_recv_start(void)

{
  undefined4 status;
  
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


