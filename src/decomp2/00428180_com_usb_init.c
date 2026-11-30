/* 00428180 com_usb_init */

int com_usb_init(void)

{
  int iVar1;
  
  DAT_00489884 = serial_open("/dev/ttyGS0");
  if (-1 < DAT_00489884) {
    iVar1 = serial_setup(DAT_00489884,2000000,8,0x4e,1);
    if (iVar1 < 0) {
      err_quit("setup usb err");
    }
  }
  return DAT_00489884;
}


