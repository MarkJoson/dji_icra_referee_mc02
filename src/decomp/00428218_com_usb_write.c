/* 00428218 com_usb_write */

ssize_t com_usb_write(void *tx_buf,size_t len)

{
  ssize_t write_ret;
  
  if (g_com_usb_fd < 1) {
    return -1;
  }
  write_ret = write(g_com_usb_fd,tx_buf,len);
  return write_ret;
}


