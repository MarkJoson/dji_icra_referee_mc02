/* 004287fc com_forword */
#define k_fdset_bytes 0x80
#define k_com_rx_chunk 0x1000

void com_forword(void)

{
  int work_i;
  uint *p_fd_slot;
  undefined4 rx_len;
  uint fd;
  undefined4 *p_fdset_word;
  uint max_fd;
  undefined1 rx_buf [4096];
  unsigned char __pad16[16]; unsigned char __frame[4240];
/* fd_set watched by select(); meta_lo/meta_hi are the 8-byte protocol
   receive metadata forwarded with each packet. */
#define select_fdset (*( fd_set * )( __frame + 0 ))
#define meta_lo (*( undefined4 * )( __frame + 128 ))

  uint meta_hi;
  
  if (((g_com_usb_reset_pending != '\0') && (work_i = com_usb_deinit(), work_i == 0)) &&
     (work_i = com_usb_init(), work_i != -1)) {
    g_com_usb_reset_pending = '\0';
  }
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
  } while (p_fd_slot != (uint *)0x489894);
  work_i = select(max_fd + 1,&select_fdset,(fd_set *)0x0,(fd_set *)0x0,(timeval *)0x0);
  if (work_i == -1) {
    err_ret("com read select error");
  }
  work_i = get_forword_mode();
  if (work_i == 1) {
    if ((int)g_com_usb_fd < 1) goto LAB_004289d4;
    if ((select_fdset.fds_bits[g_com_usb_fd >> 5] >> (g_com_usb_fd & 0x1f) & 1U) == 0)
    goto LAB_004289d4;
    select_fdset.fds_bits[g_com_usb_fd >> 5] =
         ~(1 << (g_com_usb_fd & 0x1f)) & select_fdset.fds_bits[g_com_usb_fd >> 5];
    rx_len = com_usb_read(rx_buf,k_com_rx_chunk);
  }
  else {
    work_i = get_forword_mode();
    if ((work_i != 2) || ((int)g_com_svrsock_fd < 1)) goto LAB_004289d4;
    if ((select_fdset.fds_bits[g_com_svrsock_fd >> 5] >> (g_com_svrsock_fd & 0x1f) & 1U) == 0)
    goto LAB_004289d4;
    select_fdset.fds_bits[g_com_svrsock_fd >> 5] =
         ~(1 << (g_com_svrsock_fd & 0x1f)) & select_fdset.fds_bits[g_com_svrsock_fd >> 5];
    rx_len = com_svrsock_read(rx_buf,k_com_rx_chunk,&meta_lo);
  }
  com_forword_check_magic(rx_buf,rx_len,&g_com_forword_svrsock_match_index);
  com_uart1_write(rx_buf,rx_len);
LAB_004289d4:
  if (0 < (int)g_com_uart1_fd) {
    if ((select_fdset.fds_bits[g_com_uart1_fd >> 5] >> (g_com_uart1_fd & 0x1f) & 1U) != 0) {
      select_fdset.fds_bits[g_com_uart1_fd >> 5] =
           ~(1 << (g_com_uart1_fd & 0x1f)) & select_fdset.fds_bits[g_com_uart1_fd >> 5];
      rx_len = com_uart1_read(rx_buf,k_com_rx_chunk);
      com_forword_check_magic(rx_buf,rx_len,&g_com_forword_uart_match_index);
      work_i = get_forword_mode();
      if (work_i == 1) {
        com_usb_write(rx_buf,rx_len);
      }
      else {
        work_i = get_forword_mode(rx_buf);
        if (work_i == 2) {
          meta_lo = 0xffffff;
          meta_hi = CONCAT13(0xff,meta_hi._1_3_);
          meta_hi = meta_hi | 0xffff00;
          protocol_user_rcv_data(rx_buf,rx_len,0xffffff);
          tiny_protocol_unpack(meta_lo,meta_hi);
        }
      }
    }
  }
  return;
}


