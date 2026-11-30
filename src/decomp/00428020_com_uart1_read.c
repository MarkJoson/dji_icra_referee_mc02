/* 00428020 com_uart1_read */

ssize_t com_uart1_read(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (DAT_00489880 < 1) {
    return -1;
  }
  sVar1 = read(DAT_00489880,param_1,param_2);
  return sVar1;
}


