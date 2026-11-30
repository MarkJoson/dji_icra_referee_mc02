/* 00428d74 cli_conn */
#define k_sock_mode_0700 0x1c0
#define k_sockaddr_un_len 0x6e
#define k_sock_path_max 0x6c

int cli_conn(char *server_path)

{
  bool unlink_on_err;
  size_t path_len;
  int_u *p_errno;
  int sock_fd;
  __pid_t pid;
  int ret;
  int saved_errno;
  unsigned char __pad16[16]; unsigned char __frame[232];
/* bind_addr is the client sockaddr_un passed to bind(); peer_addr is the
   server sockaddr_un passed to connect(). */
#define peer_addr (*( sockaddr (*)[7] )( __frame + 0 ))
#define bind_addr (*( sockaddr (*)[7] )( __frame + 112 ))

  path_len = strlen(server_path);
  if (path_len < k_sock_path_max) {
    sock_fd = socket(1,2,0);
    if (-1 < sock_fd) {
      memset(bind_addr,0,k_sockaddr_un_len);
      bind_addr[0].sa_family = 1;
      pid = getpid();
      sprintf(bind_addr[0].sa_data,"%s%05ld","/tmp/",pid);
      path_len = strlen(bind_addr[0].sa_data);
      unlink(bind_addr[0].sa_data);
      ret = bind(sock_fd,bind_addr,path_len + 2);
      if (ret < 0) {
        unlink_on_err = false;
        ret = -2;
      }
      else {
        ret = chmod(bind_addr[0].sa_data,k_sock_mode_0700);
        if (ret < 0) {
          unlink_on_err = true;
          ret = -3;
        }
        else {
          memset(peer_addr,0,k_sockaddr_un_len);
          peer_addr[0].sa_family = 1;
          strcpy(peer_addr[0].sa_data,server_path);
          path_len = strlen(server_path);
          ret = connect(sock_fd,peer_addr,path_len + 2);
          if (-1 < ret) {
            return sock_fd;
          }
          unlink_on_err = true;
          ret = -4;
        }
      }
      p_errno = __errno_location();
      saved_errno = *p_errno;
      close(sock_fd);
      if (unlink_on_err) {
        unlink(bind_addr[0].sa_data);
      }
      *p_errno = saved_errno;
      return ret;
    }
  }
  else {
    p_errno = __errno_location();
    *p_errno = 0x4e;
  }
  return -1;
}


