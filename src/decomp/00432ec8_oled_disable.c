/* 00432ec8 oled_disable */

int oled_disable(void)

{
  int fd;
  int result;
  
  fd = open("/dev/rm_oled",2);
  if (fd < 0) {
    result = -1;
  }
  else {
    result = ioctl(fd,0x20006b03);
    close(fd);
  }
  return result;
}


