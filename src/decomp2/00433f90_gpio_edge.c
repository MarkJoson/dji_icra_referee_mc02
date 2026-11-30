/* 00433f90 gpio_edge */

int gpio_edge(int param_1,int param_2)

{
  int __fd;
  size_t __n;
  ssize_t sVar1;
  int iVar2;
  char acStack_70 [64];
  char acStack_30 [36];
  
  memcpy(acStack_30,&DAT_0044bbf8,0x19);
  iVar2 = 0;
  if (param_2 - 1U < 3) {
    iVar2 = (int)(char)(&DAT_0044bc1f)[param_2];
  }
  snprintf(acStack_70,0x40,"/sys/class/gpio/gpio%d/edge",param_1);
  __fd = open(acStack_70,1);
  if (__fd < 0) {
    iVar2 = -1;
  }
  else {
    __n = strlen(acStack_30 + iVar2);
    sVar1 = write(__fd,acStack_30 + iVar2,__n);
    iVar2 = sVar1 >> 0x1f;
    close(__fd);
  }
  return iVar2;
}


