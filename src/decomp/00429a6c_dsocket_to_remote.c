/* 00429a6c dsocket_to_remote */

void dsocket_to_remote(void *buf,size_t len)

{
  write(g_dsocket_client_fds,buf,len);
  return;
}


