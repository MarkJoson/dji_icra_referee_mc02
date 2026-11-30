/* 00433dc8 gpio_direction */

int gpio_direction(int param_1,int param_2)

{
  int __fd;
  ssize_t sVar1;
  int iVar2;
  char acStack_58 [64];
  unsigned char __pad16[16]; unsigned char __frame[22];
#define local_18 (*( undefined4 * )( __frame + 0 ))
#define local_14 (*( undefined2 * )( __frame + 4 ))
#define local_12 (*( undefined1 * )( __frame + 6 ))

  local_18 = DAT_0044bbf0;
  local_14 = DAT_0044bbf4;
  local_12 = DAT_0044bbf6;
  snprintf(acStack_58,0x40,"/sys/class/gpio/gpio%d/direction",param_1);
  __fd = open(acStack_58,1);
  if (__fd < 0) {
    iVar2 = -1;
  }
  else {
    sVar1 = write(__fd,acStack_58 + (-(uint)(param_2 != 0) & 3) + 0x40,(param_2 != 0) + 2);
    iVar2 = sVar1 >> 0x1f;
    close(__fd);
  }
  return iVar2;
}


