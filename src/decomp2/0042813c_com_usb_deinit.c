/* 0042813c com_usb_deinit */

undefined4 com_usb_deinit(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = serial_close(DAT_00489884);
  if (iVar1 == 0) {
    DAT_00489884 = 0xffffffff;
    uVar2 = 0;
  }
  else {
    uVar2 = 0xffffffff;
  }
  return uVar2;
}


