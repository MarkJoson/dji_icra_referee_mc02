/* 004297f0 dsocket_thread */
#define k_fdset_word_count 0x20
#define k_dsocket_rx_chunk 0x200

void dsocket_thread(void)

{
  undefined4 *p_fd_slot;
  uint fd_work;
  ssize_t read_len;
  uint fd;
  int work_i;
  uint *p_client_fd;
  undefined1 rx_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[47];
/* fd_set rebuilt each loop over the listen socket and client fds. */
#define select_fdset (*( fd_set * )( __frame + 0 ))
  p_fd_slot = &g_dsocket_client_fds;
  do {
    *p_fd_slot = 0xffffffff;
    p_fd_slot = p_fd_slot + 1;
  } while (p_fd_slot != &g_dsocket_listen_fd);
  g_dsocket_listen_fd = serv_listen("/tmp/rm_domain_socket",10);
  if ((int)g_dsocket_listen_fd < 0) {
    work_i = 0;
  }
  else {
    fd_work = 0;
LAB_00429934:
    for (; fd_work < k_fdset_word_count; fd_work = fd_work + 1) {
      select_fdset.fds_bits[fd_work] = 0;
    }
    select_fdset.fds_bits[g_dsocket_listen_fd >> 5] =
         select_fdset.fds_bits[g_dsocket_listen_fd >> 5] | 1 << (g_dsocket_listen_fd & 0x1f);
    p_client_fd = (uint *)&g_dsocket_client_fds;
    fd_work = g_dsocket_listen_fd;
    do {
      fd = *p_client_fd;
      if ((fd != 0xffffffff) &&
         (select_fdset.fds_bits[fd >> 5] = select_fdset.fds_bits[fd >> 5] | 1 << (fd & 0x1f),
         (int)fd_work < (int)fd)) {
        fd_work = fd;
      }
      p_client_fd = p_client_fd + 1;
    } while (p_client_fd != &g_dsocket_listen_fd);
    work_i = select(fd_work + 1,&select_fdset,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
    if (work_i != -1) {
      work_i = g_dsocket_client_fds;
      if (((select_fdset.fds_bits[g_dsocket_listen_fd >> 5] >> (g_dsocket_listen_fd & 0x1f) & 1U) != 0) &&
         (work_i = serv_accept(g_dsocket_listen_fd,rx_buf), work_i == -1)) {
        perror("accept fail, error:%s");
        work_i = g_dsocket_client_fds;
      }
      g_dsocket_client_fds = work_i;
      p_client_fd = (uint *)&g_dsocket_client_fds;
      work_i = 0;
      do {
        fd_work = *p_client_fd;
        if ((0 < (int)fd_work) && ((select_fdset.fds_bits[fd_work >> 5] >> (fd_work & 0x1f) & 1U) != 0)) {
          while (read_len = read(*p_client_fd,rx_buf,k_dsocket_rx_chunk), 0 < read_len) {
            if (p_dsocket_rcv_handler != (code *)0x0) {
              (*p_dsocket_rcv_handler)(rx_buf,read_len);
            }
          }
          if (read_len != 0) {
            perror("receive data failed");
            close((&g_dsocket_client_fds)[work_i]);
            fd_work = 0;
            goto LAB_00429934;
          }
        }
        work_i = work_i + 1;
        p_client_fd = p_client_fd + 1;
      } while (work_i != 10);
      fd_work = 0;
      goto LAB_00429934;
    }
    perror("select error:%s.");
    work_i = -1;
  }
                    /* WARNING: Subroutine does not return */
  exit(work_i);
}


