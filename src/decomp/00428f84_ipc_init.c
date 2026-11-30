/* 00428f84 ipc_init */
#define k_sun_path_copy_len 0x6b
#define k_sockaddr_un_len 0x6e

undefined4 ipc_init(void)

{
  int bind_ret;
  
  srv_fd = socket(1,1,0);
  if ((srv_fd < 0) || (cli_fd = socket(1,1,0), cli_fd < 0)) {
    return 1;
  }
  srv_addr = 1;
  strncpy(&k_ipc_server_sock_path,"/tmp/rm_deamon.server",k_sun_path_copy_len);
  cli_addr = 1;
  strncpy(&k_ipc_client_sock_path,"/tmp/rm_deamon.client",k_sun_path_copy_len);
  unlink("/tmp/rm_deamon.client");
  bind_ret = bind(cli_fd,(sockaddr *)&cli_addr,k_sockaddr_un_len);
  if (bind_ret == -1) {
    close(cli_fd);
    unlink("/tmp/rm_deamon.server");
    return 0xffffffff;
  }
  return 0;
}


