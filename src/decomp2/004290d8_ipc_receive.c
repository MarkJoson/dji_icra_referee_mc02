/* 004290d8 ipc_receive */

ssize_t ipc_receive(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  socklen_t local_10 [3];
  
  local_10[0] = 0x6e;
  if (cli_fd < 0) {
    sVar1 = -1;
  }
  else {
    sVar1 = recvfrom(cli_fd,param_1,param_2,0,(sockaddr *)&srv_addr,local_10);
  }
  return sVar1;
}


