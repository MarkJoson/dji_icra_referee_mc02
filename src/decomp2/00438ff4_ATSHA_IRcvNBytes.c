/* 00438ff4 ATSHA_IRcvNBytes */

undefined4 ATSHA_IRcvNBytes(void *param_1,uint param_2)

{
  int __fd;
  
  __fd = open("/dev/rm_atsha204a",2);
  if (__fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
  }
  else {
    read(__fd,param_1,param_2 & 0xffff);
    close(__fd);
  }
  return 0;
}


