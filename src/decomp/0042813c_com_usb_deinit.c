/* 0042813c com_usb_deinit */

undefined4 com_usb_deinit(void)

{
  int close_ret;
  undefined4 ret;
  
  close_ret = serial_close(g_com_usb_fd);
  if (close_ret == 0) {
    g_com_usb_fd = 0xffffffff;
    ret = 0;
  }
  else {
    ret = 0xffffffff;
  }
  return ret;
}


