/* 00428be8 serv_accept */
#define k_sock_mode_0700 0x1c0
#define k_sockaddr_un_len 0x6e

int serv_accept(int listen_fd,__gid_t *peer_gid)

{
  char *peer_path;
  int sock_fd;
  int ret;
  time_t now_sec;
  int cutoff_sec;
  int_u *p_errno;
  stat file_stat;
  sockaddr peer_addr [7];
  unsigned char __pad16[16]; unsigned char __frame[16];
/* socklen_t storage for accept(); peer_addr receives the peer sockaddr_un
   and file_stat checks that the socket file is fresh and mode 0700. */
#define addr_len (*( socklen_t (*)[2] )( __frame + 0 ))
  peer_path = (char *)heap_malloc(0x6d);
  if (peer_path == (char *)0x0) {
    ret = -1;
  }
  else {
    addr_len[0] = k_sockaddr_un_len;
    sock_fd = accept(listen_fd,peer_addr,addr_len);
    if (sock_fd < 0) {
      heap_free(peer_path);
      ret = -2;
    }
    else {
      addr_len[0] = addr_len[0] - 2;
      memcpy(peer_path,peer_addr[0].sa_data,addr_len[0]);
      peer_path[addr_len[0]] = '\0';
      ret = stat(peer_path,&file_stat);
      if (ret < 0) {
        ret = -3;
      }
      else {
        ret = -4;
        if (((file_stat.st_nlink & 0xf000) == 0xc000) &&
           (ret = -5, (file_stat.st_nlink & 0x1ff) == k_sock_mode_0700)) {
          now_sec = time((time_t *)0x0);
          cutoff_sec = now_sec + -0x1e;
          if (file_stat.st_atim.tv_nsec < cutoff_sec) {
            ret = -6;
          }
          else {
            ret = -6;
            if ((cutoff_sec <= file_stat.st_ctim.tv_nsec) && (cutoff_sec <= file_stat.st_mtim.tv_nsec)) {
              if (peer_gid != (__gid_t *)0x0) {
                *peer_gid = file_stat.st_gid;
              }
              unlink(peer_path);
              heap_free(peer_path);
              return sock_fd;
            }
          }
        }
      }
      p_errno = __errno_location();
      cutoff_sec = *p_errno;
      close(sock_fd);
      heap_free(peer_path);
      *p_errno = cutoff_sec;
    }
  }
  return ret;
}


