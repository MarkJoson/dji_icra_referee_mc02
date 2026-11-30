/* 00428f00 ipc_deinit */

undefined4 ipc_deinit(void)

{
  int close_ret;
  
  if (-1 < srv_fd) {
    close_ret = close(srv_fd);
    if (close_ret != 0) {
      return 0xffffffff;
    }
    srv_fd = -1;
  }
  if (-1 < cli_fd) {
    close_ret = close(cli_fd);
    if (close_ret != 0) {
      return 0xffffffff;
    }
    cli_fd = -1;
  }
  unlink("/tmp/rm_deamon.client");
  unlink("/tmp/rm_deamon.server");
  return 0;
}


