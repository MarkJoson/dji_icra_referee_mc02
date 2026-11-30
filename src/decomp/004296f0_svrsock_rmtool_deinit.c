/* 004296f0 svrsock_rmtool_deinit */

void svrsock_rmtool_deinit(void)

{
  if (-1 < g_svrsock_fd) {
    close(g_svrsock_fd);
    g_svrsock_fd = -1;
  }
  return;
}


