/* 00429608 svrsock_init_rmtool */

int svrsock_init_rmtool(void)

{
  int ret;
  
  g_svrsock_rmtool_fd = socket(2,1,0);
  if (-1 < g_svrsock_rmtool_fd) {
    g_svrsock_rmtool_local_addr = 2;
    g_svrsock_rmtool_local_ip = 0;
    g_svrsock_rmtool_local_pad0 = 0;
    g_svrsock_rmtool_local_pad1 = 0;
    g_svrsock_rmtool_local_port = 0xea61;
    ret = svrsock_config_socket(g_svrsock_rmtool_fd);
    if (ret < 0) {
      return -1;
    }
    ret = bind(g_svrsock_rmtool_fd,(sockaddr *)&g_svrsock_rmtool_local_addr,0x10);
    if (-1 < ret) {
      g_svrsock_rmtool_peer_addr = 2;
      g_svrsock_rmtool_peer_port = 0xf30e;
      g_svrsock_rmtool_peer_ip = 0;
      g_svrsock_rmtool_peer_pad0 = 0;
      g_svrsock_rmtool_peer_pad1 = 0;
      ret = inet_pton(2,"192.168.1.2",&g_svrsock_rmtool_peer_ip);
      if (0 < ret) {
        return g_svrsock_rmtool_fd;
      }
      printf("inet_pton error for %s\n","192.168.1.2");
    }
  }
  return -1;
}


