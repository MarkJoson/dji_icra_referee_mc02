/* 00428428 com_server_write */

ssize_t com_server_write(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (DAT_004916cc == DAT_00489884) {
    sVar1 = write(DAT_004916cc,param_1,param_2);
    return sVar1;
  }
  if (DAT_004916cc == DAT_00489888) {
    sVar1 = svrsock_send();
    return sVar1;
  }
  return -1;
}


