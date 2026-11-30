/* 00433f0c gpio_read */

int gpio_read(int param_1)

{
  int iVar1;
  ssize_t sVar2;
  char acStack_50 [64];
  char acStack_10 [8];
  
  snprintf(acStack_50,0x40,"/sys/class/gpio/gpio%d/value",param_1);
  iVar1 = open(acStack_50,0);
  if (-1 < iVar1) {
    sVar2 = read(iVar1,acStack_10,3);
    if (-1 < sVar2) {
      close(iVar1);
      iVar1 = atoi(acStack_10);
      return iVar1;
    }
    close(iVar1);
  }
  return -1;
}


