/* 00433d44 gpio_unexport */

int gpio_unexport(int param_1)

{
  int __fd;
  size_t __n;
  ssize_t sVar1;
  int iVar2;
  char acStack_50 [68];
  
  __fd = open("/sys/class/gpio/unexport",1);
  if (__fd < 0) {
    iVar2 = -1;
  }
  else {
    __n = snprintf(acStack_50,0x40,"%d",param_1);
    sVar1 = write(__fd,acStack_50,__n);
    iVar2 = sVar1 >> 0x1f;
    close(__fd);
  }
  return iVar2;
}


