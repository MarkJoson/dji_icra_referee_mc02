/* 00427fa8 com_uart1_init */

int com_uart1_init(void)

{
  /* wave 2: setup_ret is the serial_setup result; err_msg is the fatal error text. */
  int setup_ret;
  char *p_err_text;
  
  g_com_uart1_fd = serial_open("/dev/ttyATH0");
  if (g_com_uart1_fd < 0) {
    p_err_text = "open usart1 err";
  }
  else {
    setup_ret = serial_setup(g_com_uart1_fd,2000000,8,0x4e,1);
    if (-1 < setup_ret) {
      return g_com_uart1_fd;
    }
    p_err_text = "setup usart1 err";
  }
  err_quit(p_err_text);
  return g_com_uart1_fd;
}


