/* 00428020 com_uart1_read */

ssize_t com_uart1_read(void *rx_buf,size_t len)

{
  ssize_t read_ret;
  
  if (g_com_uart1_fd < 1) {
    return -1;
  }
  read_ret = read(g_com_uart1_fd,rx_buf,len);
  return read_ret;
}


