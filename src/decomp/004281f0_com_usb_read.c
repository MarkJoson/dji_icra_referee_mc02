/* 004281f0 com_usb_read */

ssize_t com_usb_read(void *rx_buf,size_t len)

{
  ssize_t read_ret;
  
  if (g_com_usb_fd < 1) {
    return -1;
  }
  read_ret = read(g_com_usb_fd,rx_buf,len);
  return read_ret;
}


