/* 004290d8 ipc_receive */
#define k_sockaddr_un_len 0x6e

ssize_t ipc_receive(void *buf,size_t len)

{
  ssize_t recv_ret;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_len (*( socklen_t (*)[3] )( __frame + 0 ))
  addr_len[0] = k_sockaddr_un_len;
  if (cli_fd < 0) {
    recv_ret = -1;
  }
  else {
    recv_ret = recvfrom(cli_fd,buf,len,0,(sockaddr *)&srv_addr,addr_len);
  }
  return recv_ret;
}


