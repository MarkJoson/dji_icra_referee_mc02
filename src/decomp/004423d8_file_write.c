/* 004423d8 file_write */

ssize_t file_write(char *param_1,void *param_2,size_t param_3,__off_t param_4)

{
  int __fd;
  ssize_t sVar1;
  __off_t _Var2;
  
  __fd = open(param_1,0x101);
  if (__fd < 0) {
    printf("open %s Error\n",param_1);
    sVar1 = -1;
  }
  else {
    _Var2 = lseek(__fd,param_4,0);
    if (_Var2 < 0) {
      close(__fd);
      sVar1 = -1;
    }
    else {
      sVar1 = write(__fd,param_2,param_3);
      close(__fd);
    }
  }
  return sVar1;
}


