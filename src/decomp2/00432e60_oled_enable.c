/* 00432e60 oled_enable */

int oled_enable(void)

{
  int __fd;
  int iVar1;
  
  __fd = open("/dev/rm_oled",2);
  if (__fd < 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = ioctl(__fd,0x20006b02);
    close(__fd);
  }
  return iVar1;
}


