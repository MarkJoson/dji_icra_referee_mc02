/* 00429238 svrsock_init */

int svrsock_init(void)

{
  int ret;
  char *err_ip;
  
  g_svrsock_fd = socket(2,1,0);
  if (g_svrsock_fd < 0) {
    return -1;
  }
  g_svrsock_local_addr = 2;
  g_svrsock_local_ip = 0;
  g_svrsock_local_pad0 = 0;
  g_svrsock_local_pad1 = 0;
  g_svrsock_local_port = 60000;
  ret = svrsock_config_socket(g_svrsock_fd);
  if (ret < 0) {
    return -1;
  }
  ret = bind(g_svrsock_fd,(sockaddr *)&g_svrsock_local_addr,0x10);
  if (ret < 0) {
    return -1;
  }
  g_svrsock_peer_addr = 2;
  g_svrsock_peer_ip = 0;
  g_svrsock_peer_pad0 = 0;
  g_svrsock_peer_pad1 = 0;
  g_svrsock_peer_port = 0xf295;
  ret = inet_pton(2,"192.168.1.2",&g_svrsock_peer_ip);
  if (ret < 1) {
    return -1;
  }
  g_svrsock_rmtool_fd = socket(2,1,0);
  if (g_svrsock_rmtool_fd < 0) {
    return -1;
  }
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
  if (ret < 0) {
    return -1;
  }
  g_svrsock_rmtool_peer_addr = 2;
  g_svrsock_rmtool_peer_ip = 0;
  g_svrsock_rmtool_peer_pad0 = 0;
  g_svrsock_rmtool_peer_pad1 = 0;
  g_svrsock_rmtool_peer_port = 0xf30e;
  ret = inet_pton(2,"192.168.1.2",&g_svrsock_rmtool_peer_ip);
  if (0 < ret) {
    g_svrsock_rm_log_addr = 2;
    g_svrsock_rm_log_ip = 0;
    g_svrsock_rm_log_pad0 = 0;
    g_svrsock_rm_log_pad1 = 0;
    g_svrsock_rm_log_port = 0xf296;
    ret = inet_pton(2,"192.168.1.2",&g_svrsock_rm_log_ip);
    if (0 < ret) {
      g_svrsock_rm_log_binary_addr = 2;
      g_svrsock_rm_log_binary_port = 0xf297;
      g_svrsock_rm_log_binary_ip = 0;
      g_svrsock_rm_log_binary_pad0 = 0;
      g_svrsock_rm_log_binary_pad1 = 0;
      ret = inet_pton(2,"192.168.1.4",&g_svrsock_rm_log_binary_ip);
      if (0 < ret) {
        return g_svrsock_fd;
      }
      err_ip = "192.168.1.4";
      goto override_prt_429420_c32105f2;
    }
  }
  err_ip = "192.168.1.2";
override_prt_429420_c32105f2:
  printf("inet_pton error for %s\n",err_ip);
  return -1;
}


