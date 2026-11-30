/* 00428428 com_server_write */

ssize_t com_server_write(void *buf,size_t len)

{
  ssize_t write_ret;
  
  if (g_com_server_if_fd == g_com_usb_fd) {
    write_ret = write(g_com_server_if_fd,buf,len);
    return write_ret;
  }
  if (g_com_server_if_fd == g_com_svrsock_fd) {
    write_ret = svrsock_send();
    return write_ret;
  }
  return -1;
}


