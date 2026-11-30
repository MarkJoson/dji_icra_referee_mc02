/* 0042907c ipc_send */

ssize_t ipc_send(void *param_1,size_t param_2)

{
  ssize_t sVar1;
  
  if (cli_fd < 0) {
    return -1;
  }
  sVar1 = sendto(cli_fd,param_1,param_2,0,(sockaddr *)&srv_addr,0x6e);
  return sVar1;
}


