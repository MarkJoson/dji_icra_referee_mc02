/* 0042907c ipc_send */
#define k_sockaddr_un_len 0x6e

ssize_t ipc_send(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (cli_fd < 0) {
    return -1;
  }
  send_ret = sendto(cli_fd,buf,len,0,(sockaddr *)&srv_addr,k_sockaddr_un_len);
  return send_ret;
}


