/* 00428ad0 serv_listen */
#define k_sockaddr_un_len 0x6e
#define k_sock_path_max 0x6c

int serv_listen(char *sock_path,int backlog)

{
  size_t path_len;
  int_u *p_errno;
  int sock_fd;
  int ret;
  int saved_errno;
  unsigned char __pad16[16]; unsigned char __frame[120];
#define bind_addr (*( sockaddr (*)[7] )( __frame + 0 ))
  path_len = strlen(sock_path);
  if (path_len < k_sock_path_max) {
    sock_fd = socket(1,2,0);
    if (sock_fd < 0) {
      ret = -2;
    }
    else {
      unlink(sock_path);
      memset(bind_addr,0,k_sockaddr_un_len);
      bind_addr[0].sa_family = 1;
      strcpy(bind_addr[0].sa_data,sock_path);
      path_len = strlen(sock_path);
      ret = bind(sock_fd,bind_addr,path_len + 2);
      if (ret < 0) {
        perror("kk");
        ret = -3;
      }
      else {
        ret = listen(sock_fd,backlog);
        if (-1 < ret) {
          return sock_fd;
        }
        ret = -4;
      }
      p_errno = __errno_location();
      saved_errno = *p_errno;
      close(sock_fd);
      *p_errno = saved_errno;
    }
  }
  else {
    p_errno = __errno_location();
    *p_errno = 0x4e;
    ret = -1;
  }
  return ret;
}


