/* 00428218 com_usb_write */

ssize_t com_usb_write(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (DAT_00489884 < 1) {
    return -1;
  }
  sVar1 = write(DAT_00489884,param_1,param_2);
  return sVar1;
}


