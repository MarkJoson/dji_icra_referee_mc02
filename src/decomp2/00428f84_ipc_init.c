/* 00428f84 ipc_init */

undefined4 ipc_init(void)

{
  int iVar1;
  
  srv_fd = socket(1,1,0);
  if ((srv_fd < 0) || (cli_fd = socket(1,1,0), cli_fd < 0)) {
    return 1;
  }
  srv_addr = 1;
  strncpy(&DAT_01897bbe,"/tmp/rm_deamon.server",0x6b);
  cli_addr = 1;
  strncpy(&DAT_01897c2e,"/tmp/rm_deamon.client",0x6b);
  unlink("/tmp/rm_deamon.client");
  iVar1 = bind(cli_fd,(sockaddr *)&cli_addr,0x6e);
  if (iVar1 == -1) {
    close(cli_fd);
    unlink("/tmp/rm_deamon.server");
    return 0xffffffff;
  }
  return 0;
}


