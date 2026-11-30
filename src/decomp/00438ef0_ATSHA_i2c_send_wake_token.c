/* 00438ef0 ATSHA_i2c_send_wake_token */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void ATSHA_i2c_send_wake_token(void)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
    return;
  }
  ioctl(dev_fd,0x80046b01,0);
  close(dev_fd);
  return;
}


