/* 00439550 lib_ir_recv_stop */

undefined4 lib_ir_recv_stop(void)

{
  undefined4 uVar1;
  
  if (DAT_00492d70 == -1) {
    printf("###open %s ERROR###\n",&DAT_00492d74);
    perror("###open###");
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
    ioctl(DAT_00492d70,0x20005301,0);
  }
  return uVar1;
}


