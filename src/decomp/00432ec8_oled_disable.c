/* 00432ec8 oled_disable */

int oled_disable(void)

{
  int __fd;
  int iVar1;
  
  __fd = open("/dev/rm_oled",2);
  if (__fd < 0) {
    iVar1 = -1;
  }
  else {
    iVar1 = ioctl(__fd,0x20006b03);
    close(__fd);
  }
  return iVar1;
}


