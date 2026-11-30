/* 00429548 svrsock_send_rm_log_binary */

ssize_t svrsock_send_rm_log_binary(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_fd,buf,len,0,(sockaddr *)&g_svrsock_rm_log_binary_addr,0x10);
  return send_ret;
}


