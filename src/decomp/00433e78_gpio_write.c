/* 00433e78 gpio_write */

int gpio_write(int param_1,int param_2)

{
  int __fd;
  ssize_t sVar1;
  int iVar2;
  char acStack_58 [64];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define local_18 (*( char (*)[12] )( __frame + 0 ))
  local_18[0] = '0';
  local_18[1] = '1';
  local_18[2] = 0;
  snprintf(acStack_58,0x40,"/sys/class/gpio/gpio%d/value",param_1);
  __fd = open(acStack_58,1);
  if (__fd < 0) {
    iVar2 = -1;
  }
  else {
    sVar1 = write(__fd,acStack_58 + (param_2 != 0) + 0x40,1);
    iVar2 = sVar1 >> 0x1f;
    close(__fd);
  }
  return iVar2;
}


