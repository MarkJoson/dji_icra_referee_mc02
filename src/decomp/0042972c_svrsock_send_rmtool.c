/* 0042972c svrsock_send_rmtool */

ssize_t svrsock_send_rmtool(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_rmtool_fd,buf,len,0,(sockaddr *)&g_svrsock_rmtool_peer_addr,0x10);
  return send_ret;
}


