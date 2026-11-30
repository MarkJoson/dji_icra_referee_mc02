/* 00438f68 ATSHA_ISendNBytes */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 ATSHA_ISendNBytes(void *buf,uint length)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
  }
  else {
    write(dev_fd,buf,length & 0xff);
    close(dev_fd);
  }
  return 0;
}


