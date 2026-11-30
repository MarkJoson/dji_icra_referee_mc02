/* 00432e60 oled_enable */

int oled_enable(void)

{
  int fd;
  int result;
  
  fd = open("/dev/rm_oled",2);
  if (fd < 0) {
    result = -1;
  }
  else {
    result = ioctl(fd,0x20006b02);
    close(fd);
  }
  return result;
}


