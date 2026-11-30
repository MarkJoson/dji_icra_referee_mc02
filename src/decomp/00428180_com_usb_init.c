/* 00428180 com_usb_init */

int com_usb_init(void)

{
  int setup_ret;
  
  g_com_usb_fd = serial_open("/dev/ttyGS0");
  if (-1 < g_com_usb_fd) {
    setup_ret = serial_setup(g_com_usb_fd,2000000,8,0x4e,1);
    if (setup_ret < 0) {
      err_quit("setup usb err");
    }
  }
  return g_com_usb_fd;
}


