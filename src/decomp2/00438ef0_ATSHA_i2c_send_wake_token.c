/* 00438ef0 ATSHA_i2c_send_wake_token */

void ATSHA_i2c_send_wake_token(void)

{
  int __fd;
  
  __fd = open("/dev/rm_atsha204a",2);
  if (__fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
    return;
  }
  ioctl(__fd,0x80046b01,0);
  close(__fd);
  return;
}


