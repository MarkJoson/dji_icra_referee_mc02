/* 00428048 com_uart1_write */

ssize_t com_uart1_write(void *tx_buf,size_t len)

{
  ssize_t write_ret;
  int now_ms;
  uint peak_bytes;
  
  if (g_com_uart1_fd < 1) {
    write_ret = -1;
  }
  else {
    write_ret = write(g_com_uart1_fd,tx_buf,len);
    if (g_com_uart1_write_window_start_ms == 0) {
      g_com_uart1_write_window_start_ms = get_systemtime_ms(1);
    }
    else {
      g_com_uart1_write_bytes_window = write_ret + g_com_uart1_write_bytes_window;
      now_ms = get_systemtime_ms(1);
      g_com_uart1_write_interval_ms = now_ms - g_com_uart1_write_window_start_ms;
      if (1000 < g_com_uart1_write_interval_ms) {
        peak_bytes = g_com_uart1_write_bytes_window;
        if (g_com_uart1_write_bytes_window < g_com_uart1_write_peak_bytes) {
          peak_bytes = g_com_uart1_write_peak_bytes;
        }
        g_com_uart1_write_peak_bytes = peak_bytes;
        g_com_uart1_write_window_start_ms = get_systemtime_ms(1);
        g_com_uart1_write_bytes_window = 0;
      }
    }
  }
  return write_ret;
}


