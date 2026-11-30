/* 00427f68 server_if_tmp */

void server_if_tmp(void)

{
  if (g_com_server_if_fd != g_com_usb_fd) {
    g_com_server_if_fd = g_com_usb_fd;
  }
  stimer_reset(g_com_server_if_timer);
  return;
}


