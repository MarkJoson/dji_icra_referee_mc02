/* 0042978c svrsock_receive_rmtool */

ssize_t svrsock_receive_rmtool(void *buf,size_t len)

{
  ssize_t recv_ret;
  sockaddr peer_addr;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_len (*( socklen_t (*)[3] )( __frame + 0 ))
  addr_len[0] = 0x10;
  if (g_svrsock_rmtool_fd < 1) {
    recv_ret = -1;
  }
  else {
    recv_ret = recvfrom(g_svrsock_rmtool_fd,buf,len,0,&peer_addr,addr_len);
  }
  return recv_ret;
}


