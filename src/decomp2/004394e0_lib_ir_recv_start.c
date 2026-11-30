/* 004394e0 lib_ir_recv_start */

undefined4 lib_ir_recv_start(void)

{
  undefined4 uVar1;
  
  if (DAT_00492d70 == -1) {
    printf("###open %s ERROR###\n",&DAT_00492d74);
    perror("###open###");
    uVar1 = 0xffffffff;
  }
  else {
    uVar1 = 0;
    ioctl(DAT_00492d70,0x20005300,0);
  }
  return uVar1;
}


