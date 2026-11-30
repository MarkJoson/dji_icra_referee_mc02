/* 00429490 svrsock_send */

ssize_t svrsock_send(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_fd,buf,len,0,(sockaddr *)&g_svrsock_peer_addr,0x10);
  return send_ret;
}


