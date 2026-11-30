/* 004395c0 lib_ir_init */

undefined4 lib_ir_init(void)

{
  undefined4 uVar1;
  
  DAT_00492d70 = 0xffffffff;
  strcpy(&DAT_00492d74,"/dev/rm_gpio_ir");
  DAT_00492d70 = open(&DAT_00492d74,2);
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


