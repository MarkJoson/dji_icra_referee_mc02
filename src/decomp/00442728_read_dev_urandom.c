/* 00442728 read_dev_urandom */

int read_dev_urandom(void *param_1,size_t param_2)

{
  int __fd;
  ssize_t sVar1;
  int iVar2;
  
  if ((param_1 == (void *)0x0) || (__fd = open("/dev/urandom",0), __fd < 0)) {
    iVar2 = -1;
  }
  else {
    sVar1 = read(__fd,param_1,param_2);
    iVar2 = sVar1 >> 0x1f;
    close(__fd);
  }
  return iVar2;
}


