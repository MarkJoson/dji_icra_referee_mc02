/* 004284a8 com_rcv */
#define k_fdset_bytes 0x80
#define k_com_rx_chunk 0x1000

void com_rcv(void)

{ extern void dbgv(const char*,unsigned); static int s_fds_logged;

  int work_i;
  uint *p_fd_slot;
  undefined4 rx_len;
  uint fd;
  undefined4 *p_fdset_word;
  uint max_fd;
  undefined1 rx_buf [4096];
  unsigned char __pad16[16]; unsigned char __frame[3579];
/* fd_set watched by select(); peer_port is the svrsock peer port
   and meta_lo/meta_hi are the 8-byte protocol receive metadata. */
#define select_fdset (*( fd_set * )( __frame + 0 ))
#define peer_port (*( short_u * )( __frame + 130 ))
#define meta_lo (*( undefined4 * )( __frame + 144 ))
  undefined1 peer_addr [2];

  uint meta_hi;
  
  if (((g_com_usb_reset_pending != '\0') && (work_i = com_usb_deinit(), work_i == 0)) &&
     (work_i = com_usb_init(), work_i != -1)) {
    g_com_usb_reset_pending = '\0';
  }
  if(!s_fds_logged){ s_fds_logged=1; dbgv("fds_80",g_com_uart1_fd); dbgv("fds_84",g_com_usb_fd); dbgv("fds_88",g_com_svrsock_fd); dbgv("fds_8c",g_com_rmtool_fd); dbgv("fds_90",g_com_ipc_fd); }
  work_i = 0;
  do {
    p_fdset_word = (undefined4 *)((int)select_fdset.fds_bits + work_i);
    work_i = work_i + 4;
    *p_fdset_word = 0;
  } while (work_i != k_fdset_bytes);
  p_fd_slot = &g_com_uart1_fd;
  max_fd = 0;
  do {
    fd = *p_fd_slot;
    if ((-1 < (int)fd) &&
       (select_fdset.fds_bits[fd >> 5] = select_fdset.fds_bits[fd >> 5] | 1 << (fd & 0x1f),
       (int)max_fd < (int)fd)) {
      max_fd = fd;
    }
    p_fd_slot = p_fd_slot + 1;
  } while (p_fd_slot != (uint *)((uchar_u *)&g_com_ipc_fd + 4));
  work_i = select(max_fd + 1,&select_fdset,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  if (work_i == -1) {
    err_ret("com read select error");
  }
  if (0 < (int)g_com_usb_fd) {
    if ((select_fdset.fds_bits[g_com_usb_fd >> 5] >> (g_com_usb_fd & 0x1f) & 1U) != 0) {
      meta_lo = 0x1ffffff;
      meta_hi = CONCAT13(0xff,meta_hi._1_3_);
      meta_hi = meta_hi | 0xffff00;
      select_fdset.fds_bits[g_com_usb_fd >> 5] =
           ~(1 << (g_com_usb_fd & 0x1f)) & select_fdset.fds_bits[g_com_usb_fd >> 5];
      rx_len = com_usb_read(rx_buf,k_com_rx_chunk);
      protocol_user_rcv_data(rx_buf,rx_len,meta_lo,meta_hi);
    }
  }
  if (0 < (int)g_com_uart1_fd) {
    if ((select_fdset.fds_bits[g_com_uart1_fd >> 5] >> (g_com_uart1_fd & 0x1f) & 1U) != 0) {
      meta_lo = 0xffffff;
      meta_hi = CONCAT13(0xff,meta_hi._1_3_);
      meta_hi = meta_hi | 0xffff00;
      select_fdset.fds_bits[g_com_uart1_fd >> 5] =
           ~(1 << (g_com_uart1_fd & 0x1f)) & select_fdset.fds_bits[g_com_uart1_fd >> 5];
      rx_len = com_uart1_read(rx_buf,k_com_rx_chunk);
      protocol_user_rcv_data(rx_buf,rx_len,meta_lo,meta_hi);
    }
  }
  if (0 < (int)g_com_svrsock_fd) {
    if ((select_fdset.fds_bits[g_com_svrsock_fd >> 5] >> (g_com_svrsock_fd & 0x1f) & 1U) != 0) {
      meta_lo = 0x2ffffff;
      meta_hi = CONCAT13(0xff,meta_hi._1_3_);
      meta_hi = meta_hi | 0xffff00;
      select_fdset.fds_bits[g_com_svrsock_fd >> 5] =
           ~(1 << (g_com_svrsock_fd & 0x1f)) & select_fdset.fds_bits[g_com_svrsock_fd >> 5];
      rx_len = com_svrsock_read(rx_buf,k_com_rx_chunk,peer_addr);
      if (peer_port == -0xd69) {
        meta_lo = CONCAT13(6,meta_lo._1_3_);
      }
      protocol_user_rcv_data(rx_buf,rx_len,meta_lo,meta_hi);
    }
  }
  if (0 < (int)g_com_rmtool_fd) {
    if ((select_fdset.fds_bits[g_com_rmtool_fd >> 5] >> (g_com_rmtool_fd & 0x1f) & 1U) != 0) {
      meta_lo = 0x3ffffff;
      meta_hi = CONCAT13(0xff,meta_hi._1_3_);
      meta_hi = meta_hi | 0xffff00;
      select_fdset.fds_bits[g_com_rmtool_fd >> 5] =
           ~(1 << (g_com_rmtool_fd & 0x1f)) & select_fdset.fds_bits[g_com_rmtool_fd >> 5];
      rx_len = com_svrsock_read_rmtool(rx_buf,k_com_rx_chunk);
      protocol_user_rcv_data(rx_buf,rx_len,meta_lo,meta_hi);
    }
  }
  return;
}


