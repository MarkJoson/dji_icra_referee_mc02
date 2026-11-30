/* Cluster: comm
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 00427ea4_FUN_00427ea4 BYTES=778 SHA256=30b949ee5736baa12fed5238abea46a4c5c72dfdca382c19ec2a443ce9160ec8 ===== */
/* 00427ea4 com_forword_check_magic (was FUN_00427ea4) */
void com_forword_check_magic(char *scan_ptr,int scan_len,int_u *p_magic_pos) __asm__("FUN_00427ea4");
void com_forword_check_magic(char *scan_ptr,int scan_len,int_u *p_magic_pos)

{
  /* wave 2: scan_ptr/scan_len walk the receive buffer while p_magic_pos tracks the sync magic. */
  int next_pos;
  char *p_end;
  
  p_end = scan_ptr + scan_len;
  do {
    if (scan_ptr == p_end) {
      return;
    }
    next_pos = *p_magic_pos + 1;
    if (*scan_ptr == (&k_protocol_forward_frame_magic)[*p_magic_pos]) {
      *p_magic_pos = next_pos;
      if (next_pos == 0x10) {
        set_forword_mode(0);
        return;
      }
    }
    else {
      *p_magic_pos = 0;
    }
    scan_ptr = scan_ptr + 1;
  } while( true );
}



/* ===== UNIT END 00427ea4_FUN_00427ea4 ===== */
/* ===== UNIT BEGIN 00427fa8_com_uart1_init BYTES=529 SHA256=fc99584bbe32fc96ff0d76bab2e06f2d729a497949a52fae81655995b0c1cccd ===== */
/* 00427fa8 com_uart1_init */

int com_uart1_init(void)

{
  /* wave 2: setup_ret is the serial_setup result; err_msg is the fatal error text. */
  int setup_ret;
  char *p_err_text;
  
  g_com_uart1_fd = serial_open("/dev/ttyATH0");
  if (g_com_uart1_fd < 0) {
    p_err_text = "open usart1 err";
  }
  else {
    setup_ret = serial_setup(g_com_uart1_fd,2000000,8,0x4e,1);
    if (-1 < setup_ret) {
      return g_com_uart1_fd;
    }
    p_err_text = "setup usart1 err";
  }
  err_quit(p_err_text);
  return g_com_uart1_fd;
}



/* ===== UNIT END 00427fa8_com_uart1_init ===== */
/* ===== UNIT BEGIN 00428020_com_uart1_read BYTES=221 SHA256=dd6c556ef869f4e9f89c994487d4e574b58da889d98b97518ca14393f9bdad20 ===== */
/* 00428020 com_uart1_read */

ssize_t com_uart1_read(void *rx_buf,size_t len)

{
  ssize_t read_ret;
  
  if (g_com_uart1_fd < 1) {
    return -1;
  }
  read_ret = read(g_com_uart1_fd,rx_buf,len);
  return read_ret;
}



/* ===== UNIT END 00428020_com_uart1_read ===== */
/* ===== UNIT BEGIN 00428048_com_uart1_write BYTES=1031 SHA256=c53af55b5252ae98e4d6ed993b1bb94860e654ebb6846da05b37c6669c772a5e ===== */
/* 00428048 com_uart1_write */

ssize_t com_uart1_write(void *tx_buf,size_t len)

{
  ssize_t write_ret;
  int now_ms;
  uint peak_bytes;
  
  if (g_com_uart1_fd < 1) {
    write_ret = -1;
  }
  else {
    write_ret = write(g_com_uart1_fd,tx_buf,len);
    if (g_com_uart1_write_window_start_ms == 0) {
      g_com_uart1_write_window_start_ms = get_systemtime_ms(1);
    }
    else {
      g_com_uart1_write_bytes_window = write_ret + g_com_uart1_write_bytes_window;
      now_ms = get_systemtime_ms(1);
      g_com_uart1_write_interval_ms = now_ms - g_com_uart1_write_window_start_ms;
      if (1000 < g_com_uart1_write_interval_ms) {
        peak_bytes = g_com_uart1_write_bytes_window;
        if (g_com_uart1_write_bytes_window < g_com_uart1_write_peak_bytes) {
          peak_bytes = g_com_uart1_write_peak_bytes;
        }
        g_com_uart1_write_peak_bytes = peak_bytes;
        g_com_uart1_write_window_start_ms = get_systemtime_ms(1);
        g_com_uart1_write_bytes_window = 0;
      }
    }
  }
  return write_ret;
}



/* ===== UNIT END 00428048_com_uart1_write ===== */
/* ===== UNIT BEGIN 0042812c_com_usb_reset BYTES=103 SHA256=435ccfa83de0f040294a75e3762c305453f361f9d8052b0d17df1dd762b15794 ===== */
/* 0042812c com_usb_reset */

void com_usb_reset(void)

{
  g_com_usb_reset_pending = 1;
  return;
}



/* ===== UNIT END 0042812c_com_usb_reset ===== */
/* ===== UNIT BEGIN 0042813c_com_usb_deinit BYTES=271 SHA256=c8a21cc605c1270f232a25ea352a04f949ab69c032917ed9d1f5cfeeff01e9a1 ===== */
/* 0042813c com_usb_deinit */

undefined4 com_usb_deinit(void)

{
  int close_ret;
  undefined4 ret;
  
  close_ret = serial_close(g_com_usb_fd);
  if (close_ret == 0) {
    g_com_usb_fd = 0xffffffff;
    ret = 0;
  }
  else {
    ret = 0xffffffff;
  }
  return ret;
}



/* ===== UNIT END 0042813c_com_usb_deinit ===== */
/* ===== UNIT BEGIN 00428180_com_usb_init BYTES=303 SHA256=a325494f9c7b731731708823b991d738cf0fd382dc4f906490963fec4bd4dfae ===== */
/* 00428180 com_usb_init */

int com_usb_init(void)

{
  int setup_ret;
  
  g_com_usb_fd = serial_open("/dev/ttyGS0");
  if (-1 < g_com_usb_fd) {
    setup_ret = serial_setup(g_com_usb_fd,2000000,8,0x4e,1);
    if (setup_ret < 0) {
      err_quit("setup usb err");
    }
  }
  return g_com_usb_fd;
}



/* ===== UNIT END 00428180_com_usb_init ===== */
/* ===== UNIT BEGIN 004281f0_com_usb_read BYTES=213 SHA256=e754acec8cad15c9ede23bd7aac29e020ddd50275534ee7644613e98fd9bcbf9 ===== */
/* 004281f0 com_usb_read */

ssize_t com_usb_read(void *rx_buf,size_t len)

{
  ssize_t read_ret;
  
  if (g_com_usb_fd < 1) {
    return -1;
  }
  read_ret = read(g_com_usb_fd,rx_buf,len);
  return read_ret;
}



/* ===== UNIT END 004281f0_com_usb_read ===== */
/* ===== UNIT BEGIN 00428218_com_usb_write BYTES=219 SHA256=42a4be4c9d60a6b495e4327c70453eca79f22afee15ed49630765ee5c42501f8 ===== */
/* 00428218 com_usb_write */

ssize_t com_usb_write(void *tx_buf,size_t len)

{
  ssize_t write_ret;
  
  if (g_com_usb_fd < 1) {
    return -1;
  }
  write_ret = write(g_com_usb_fd,tx_buf,len);
  return write_ret;
}



/* ===== UNIT END 00428218_com_usb_write ===== */
/* ===== UNIT BEGIN 00428240_com_svrsock_init BYTES=115 SHA256=fa05518dabd7287a9484f440121d9bd33b74d4aeb969062f633b01762b493e5c ===== */
/* 00428240 com_svrsock_init */

void com_svrsock_init(void)

{
  g_com_svrsock_fd = svrsock_init();
  return;
}



/* ===== UNIT END 00428240_com_svrsock_init ===== */
/* ===== UNIT BEGIN 00428264_com_svrsock_read BYTES=263 SHA256=594d43e49382cc593e1ab57572514e4dcc687dc0087e872e3c987bbc213974bb ===== */
/* 00428264 com_svrsock_read */

void com_svrsock_read(undefined4 buf,undefined4 len,undefined4 peer_addr)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_receive(buf,len,peer_addr);
  return;
}



/* ===== UNIT END 00428264_com_svrsock_read ===== */
/* ===== UNIT BEGIN 004282b0_com_svrsock_write BYTES=231 SHA256=346c562955b15ac706e0bf41427a22f54bece2f8ba5fad92b9fa86b4158cb40b ===== */
/* 004282b0 com_svrsock_write */

void com_svrsock_write(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send(buf,len);
  return;
}



/* ===== UNIT END 004282b0_com_svrsock_write ===== */
/* ===== UNIT BEGIN 004282f4_com_svrsock_rmtool_init BYTES=135 SHA256=26d293c67fda08cd17a3c3458ddb52d600fde6076434c9a49cff55a0bf3026ae ===== */
/* 004282f4 com_svrsock_rmtool_init */

void com_svrsock_rmtool_init(void)

{
  g_com_rmtool_fd = svrsock_init_rmtool();
  return;
}



/* ===== UNIT END 004282f4_com_svrsock_rmtool_init ===== */
/* ===== UNIT BEGIN 00428318_com_svrsock_read_rmtool BYTES=253 SHA256=589d0b60c122536a586da8efc1aabbbdd5270a2b617a88f026adcc6d75a62971 ===== */
/* 00428318 com_svrsock_read_rmtool */

void com_svrsock_read_rmtool(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_receive_rmtool(buf,len);
  return;
}



/* ===== UNIT END 00428318_com_svrsock_read_rmtool ===== */
/* ===== UNIT BEGIN 0042835c_com_svrsock_write_rmtool BYTES=252 SHA256=2dd8f47cac41e93cff23e7f6f89d8f49e942739f143af78886a4620b63bed5fc ===== */
/* 0042835c com_svrsock_write_rmtool */

void com_svrsock_write_rmtool(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rmtool(buf,len);
  return;
}



/* ===== UNIT END 0042835c_com_svrsock_write_rmtool ===== */
/* ===== UNIT BEGIN 004283a0_com_svrsock_write_log BYTES=246 SHA256=c749cfd2f0c61bb742f523c9641179638c3d63a4c1760ec254cf1b6fb8e31a7d ===== */
/* 004283a0 com_svrsock_write_log */

void com_svrsock_write_log(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rm_log(buf,len);
  return;
}



/* ===== UNIT END 004283a0_com_svrsock_write_log ===== */
/* ===== UNIT BEGIN 004283e4_com_svrsock_write_log_binary BYTES=267 SHA256=8e045524d403b6d1bf0db3eb25108f732353613c3b2f53f257a815d93f8792c5 ===== */
/* 004283e4 com_svrsock_write_log_binary */

void com_svrsock_write_log_binary(undefined4 buf,undefined4 len)

{
  int ssid_type;
  
  ssid_type = WIFI_GetCurConnSsidType();
  if (ssid_type == 0) {
    return;
  }
  svrsock_send_rm_log_binary(buf,len);
  return;
}



/* ===== UNIT END 004283e4_com_svrsock_write_log_binary ===== */
/* ===== UNIT BEGIN 00428428_com_server_write BYTES=351 SHA256=748d50c0ae4a08f307239574201f4cddd5b28294fe2b2908d7ea0d623a55f59d ===== */
/* 00428428 com_server_write */

ssize_t com_server_write(void *buf,size_t len)

{
  ssize_t write_ret;
  
  if (g_com_server_if_fd == g_com_usb_fd) {
    write_ret = write(g_com_server_if_fd,buf,len);
    return write_ret;
  }
  if (g_com_server_if_fd == g_com_svrsock_fd) {
    write_ret = svrsock_send();
    return write_ret;
  }
  return -1;
}



/* ===== UNIT END 00428428_com_server_write ===== */
/* ===== UNIT BEGIN 00428474_com_ipc_init BYTES=99 SHA256=4662384f6d3b9790a9acb1d98c36e74292bc301c30b3001a7aca548ed951cd39 ===== */
/* 00428474 com_ipc_init */

void com_ipc_init(void)

{
  g_com_ipc_fd = ipc_init();
  return;
}



/* ===== UNIT END 00428474_com_ipc_init ===== */
/* ===== UNIT BEGIN 004284a8_com_rcv BYTES=3871 SHA256=7760cbc18016bde67f8b5e312ba8937c5537a8a2df701fb0d6bfa3699b46027b ===== */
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



/* ===== UNIT END 004284a8_com_rcv ===== */
/* ===== UNIT BEGIN 004287fc_com_forword BYTES=3201 SHA256=fc10c7d310a1d9fdefd81eb530dfc97153f9e6d98e539670ee32e322f7412ab1 ===== */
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



/* ===== UNIT END 004287fc_com_forword ===== */
/* ===== UNIT BEGIN 00428f00_ipc_deinit BYTES=424 SHA256=6df72d83b9820d1f8333a8f4447d122c772c268edef32f9016c4a0077a6e95bb ===== */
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



/* ===== UNIT END 00428f00_ipc_deinit ===== */
/* ===== UNIT BEGIN 00428f84_ipc_init BYTES=660 SHA256=86b7ccd3bf4cc61ce9a226e17e49a5c37b288cc97b1b9844a98f7877df1a41f4 ===== */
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



/* ===== UNIT END 00428f84_ipc_init ===== */
/* ===== UNIT BEGIN 0042907c_ipc_send BYTES=262 SHA256=8509ea147a22131273094811d70ddc5ec805c6803dfd1a3d73a7c20cc5329e07 ===== */
/* 0042907c ipc_send */
#define k_sockaddr_un_len 0x6e

ssize_t ipc_send(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (cli_fd < 0) {
    return -1;
  }
  send_ret = sendto(cli_fd,buf,len,0,(sockaddr *)&srv_addr,k_sockaddr_un_len);
  return send_ret;
}



/* ===== UNIT END 0042907c_ipc_send ===== */
/* ===== UNIT BEGIN 004290d8_ipc_receive BYTES=424 SHA256=f87961fa532df3d813590bbc396b12da17d6cc9c23fac3d0c6a282c18650fd6e ===== */
/* 004290d8 ipc_receive */
#define k_sockaddr_un_len 0x6e

ssize_t ipc_receive(void *buf,size_t len)

{
  ssize_t recv_ret;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_len (*( socklen_t (*)[3] )( __frame + 0 ))
  addr_len[0] = k_sockaddr_un_len;
  if (cli_fd < 0) {
    recv_ret = -1;
  }
  else {
    recv_ret = recvfrom(cli_fd,buf,len,0,(sockaddr *)&srv_addr,addr_len);
  }
  return recv_ret;
}



/* ===== UNIT END 004290d8_ipc_receive ===== */
/* ===== UNIT BEGIN 00429140_FUN_00429140 BYTES=1093 SHA256=82ef07bae441134ce7b81c19572d115425f933640a3913276907fb882de604d6 ===== */
/* 00429140 svrsock_config_socket (was FUN_00429140) */
int svrsock_config_socket(int sock_fd) __asm__("FUN_00429140");
int svrsock_config_socket(int sock_fd)

{
  int sockopt_ret;
  unsigned char __pad16[16]; unsigned char __frame[65555];
#define opt_flag (*( undefined4 * )( __frame + 0 ))
#define opt_buf_size (*( undefined4 * )( __frame + 4 ))

  opt_buf_size = 0x100000;
  opt_flag = 1;
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_default");
  fix_system("echo 3407872 > /proc/sys/net/core/rmem_max");
  fix_system("echo 3407872 > /proc/sys/net/core/wmem_max");
  fix_system("echo \"178926 238571 4194304\" > /proc/sys/net/ipv4/udp_mem");
  sockopt_ret = setsockopt(sock_fd,0xffff,0x1001,&opt_buf_size,4);
  if (((sockopt_ret == -1) || (sockopt_ret = setsockopt(sock_fd,0xffff,0x1002,&opt_buf_size,4), sockopt_ret == -1)) ||
     (sockopt_ret = setsockopt(sock_fd,0xffff,4,&opt_flag,4), sockopt_ret == -1)) {
    return -1;
  }
  sockopt_ret = setsockopt(sock_fd,0xffff,0x20,&opt_flag,4);
  return sockopt_ret;
}



/* ===== UNIT END 00429140_FUN_00429140 ===== */
/* ===== UNIT BEGIN 00429238_svrsock_init BYTES=2207 SHA256=3f682c21140a2202beb8fade8bb72a053ee3b3fef144aeafff9e6244df383abc ===== */
/* 00429238 svrsock_init */

int svrsock_init(void)

{
  int ret;
  char *err_ip;
  
  g_svrsock_fd = socket(2,1,0);
  if (g_svrsock_fd < 0) {
    return -1;
  }
  g_svrsock_local_addr = 2;
  g_svrsock_local_ip = 0;
  g_svrsock_local_pad0 = 0;
  g_svrsock_local_pad1 = 0;
  g_svrsock_local_port = 60000;
  ret = svrsock_config_socket(g_svrsock_fd);
  if (ret < 0) {
    return -1;
  }
  ret = bind(g_svrsock_fd,(sockaddr *)&g_svrsock_local_addr,0x10);
  if (ret < 0) {
    return -1;
  }
  g_svrsock_peer_addr = 2;
  g_svrsock_peer_ip = 0;
  g_svrsock_peer_pad0 = 0;
  g_svrsock_peer_pad1 = 0;
  g_svrsock_peer_port = 0xf295;
  ret = inet_pton(2,"192.168.1.2",&g_svrsock_peer_ip);
  if (ret < 1) {
    return -1;
  }
  g_svrsock_rmtool_fd = socket(2,1,0);
  if (g_svrsock_rmtool_fd < 0) {
    return -1;
  }
  g_svrsock_rmtool_local_addr = 2;
  g_svrsock_rmtool_local_ip = 0;
  g_svrsock_rmtool_local_pad0 = 0;
  g_svrsock_rmtool_local_pad1 = 0;
  g_svrsock_rmtool_local_port = 0xea61;
  ret = svrsock_config_socket(g_svrsock_rmtool_fd);
  if (ret < 0) {
    return -1;
  }
  ret = bind(g_svrsock_rmtool_fd,(sockaddr *)&g_svrsock_rmtool_local_addr,0x10);
  if (ret < 0) {
    return -1;
  }
  g_svrsock_rmtool_peer_addr = 2;
  g_svrsock_rmtool_peer_ip = 0;
  g_svrsock_rmtool_peer_pad0 = 0;
  g_svrsock_rmtool_peer_pad1 = 0;
  g_svrsock_rmtool_peer_port = 0xf30e;
  ret = inet_pton(2,"192.168.1.2",&g_svrsock_rmtool_peer_ip);
  if (0 < ret) {
    g_svrsock_rm_log_addr = 2;
    g_svrsock_rm_log_ip = 0;
    g_svrsock_rm_log_pad0 = 0;
    g_svrsock_rm_log_pad1 = 0;
    g_svrsock_rm_log_port = 0xf296;
    ret = inet_pton(2,"192.168.1.2",&g_svrsock_rm_log_ip);
    if (0 < ret) {
      g_svrsock_rm_log_binary_addr = 2;
      g_svrsock_rm_log_binary_port = 0xf297;
      g_svrsock_rm_log_binary_ip = 0;
      g_svrsock_rm_log_binary_pad0 = 0;
      g_svrsock_rm_log_binary_pad1 = 0;
      ret = inet_pton(2,"192.168.1.4",&g_svrsock_rm_log_binary_ip);
      if (0 < ret) {
        return g_svrsock_fd;
      }
      err_ip = "192.168.1.4";
      goto override_prt_429420_c32105f2;
    }
  }
  err_ip = "192.168.1.2";
override_prt_429420_c32105f2:
  printf("inet_pton error for %s\n",err_ip);
  return -1;
}



/* ===== UNIT END 00429238_svrsock_init ===== */
/* ===== UNIT BEGIN 00429454_svrsock_deinit BYTES=153 SHA256=1fa2bd67c6258b3f1139d55e5eee171fd7d129a7fa1de93b6419df6527b17595 ===== */
/* 00429454 svrsock_deinit */

void svrsock_deinit(void)

{
  if (-1 < g_svrsock_fd) {
    close(g_svrsock_fd);
    g_svrsock_fd = -1;
  }
  return;
}



/* ===== UNIT END 00429454_svrsock_deinit ===== */
/* ===== UNIT BEGIN 00429490_svrsock_send BYTES=249 SHA256=f89c1cdf4f0bdce20ad3a9bece0d34e88cbc80901075d113e8fe6b5992a89ee7 ===== */
/* 00429490 svrsock_send */

ssize_t svrsock_send(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_fd,buf,len,0,(sockaddr *)&g_svrsock_peer_addr,0x10);
  return send_ret;
}



/* ===== UNIT END 00429490_svrsock_send ===== */
/* ===== UNIT BEGIN 004294ec_svrsock_send_rm_log BYTES=265 SHA256=81d14eb3f72669da8510ed850750c918b052d43ab6a568037f5e1e0868fa9a0d ===== */
/* 004294ec svrsock_send_rm_log */

ssize_t svrsock_send_rm_log(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_fd,buf,len,0,(sockaddr *)&g_svrsock_rm_log_addr,0x10);
  return send_ret;
}



/* ===== UNIT END 004294ec_svrsock_send_rm_log ===== */
/* ===== UNIT BEGIN 00429548_svrsock_send_rm_log_binary BYTES=286 SHA256=5fc60d68ee0088e60c6af7dd3de4d20c78862d06808cc4c46f4536c1f97f5814 ===== */
/* 00429548 svrsock_send_rm_log_binary */

ssize_t svrsock_send_rm_log_binary(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_fd,buf,len,0,(sockaddr *)&g_svrsock_rm_log_binary_addr,0x10);
  return send_ret;
}



/* ===== UNIT END 00429548_svrsock_send_rm_log_binary ===== */
/* ===== UNIT BEGIN 004295a4_svrsock_receive BYTES=408 SHA256=3c3966bfa0e73e889a15889a97a1e607e334b189011685d8f6db7c67896e2d0d ===== */
/* 004295a4 svrsock_receive */

ssize_t svrsock_receive(void *buf,size_t len,sockaddr *peer_addr)

{
  ssize_t recv_ret;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_len (*( socklen_t (*)[3] )( __frame + 0 ))
  addr_len[0] = 0x10;
  if (g_svrsock_fd < 1) {
    recv_ret = -1;
  }
  else {
    recv_ret = recvfrom(g_svrsock_fd,buf,len,0,peer_addr,addr_len);
  }
  return recv_ret;
}



/* ===== UNIT END 004295a4_svrsock_receive ===== */
/* ===== UNIT BEGIN 00429608_svrsock_init_rmtool BYTES=950 SHA256=c042fe5cc2342f710265a0a16f7e1b6d25afe55ca497930c0f828293031c4806 ===== */
/* 00429608 svrsock_init_rmtool */

int svrsock_init_rmtool(void)

{
  int ret;
  
  g_svrsock_rmtool_fd = socket(2,1,0);
  if (-1 < g_svrsock_rmtool_fd) {
    g_svrsock_rmtool_local_addr = 2;
    g_svrsock_rmtool_local_ip = 0;
    g_svrsock_rmtool_local_pad0 = 0;
    g_svrsock_rmtool_local_pad1 = 0;
    g_svrsock_rmtool_local_port = 0xea61;
    ret = svrsock_config_socket(g_svrsock_rmtool_fd);
    if (ret < 0) {
      return -1;
    }
    ret = bind(g_svrsock_rmtool_fd,(sockaddr *)&g_svrsock_rmtool_local_addr,0x10);
    if (-1 < ret) {
      g_svrsock_rmtool_peer_addr = 2;
      g_svrsock_rmtool_peer_port = 0xf30e;
      g_svrsock_rmtool_peer_ip = 0;
      g_svrsock_rmtool_peer_pad0 = 0;
      g_svrsock_rmtool_peer_pad1 = 0;
      ret = inet_pton(2,"192.168.1.2",&g_svrsock_rmtool_peer_ip);
      if (0 < ret) {
        return g_svrsock_rmtool_fd;
      }
      printf("inet_pton error for %s\n","192.168.1.2");
    }
  }
  return -1;
}



/* ===== UNIT END 00429608_svrsock_init_rmtool ===== */
/* ===== UNIT BEGIN 004296f0_svrsock_rmtool_deinit BYTES=167 SHA256=92a06cd6c32c88c6c37d27753430439b1186f953733614011460221e5c66ea71 ===== */
/* 004296f0 svrsock_rmtool_deinit */

void svrsock_rmtool_deinit(void)

{
  if (-1 < g_svrsock_fd) {
    close(g_svrsock_fd);
    g_svrsock_fd = -1;
  }
  return;
}



/* ===== UNIT END 004296f0_svrsock_rmtool_deinit ===== */
/* ===== UNIT BEGIN 0042972c_svrsock_send_rmtool BYTES=277 SHA256=8ba6f5def36122b0ede5968ce1c79506fab7be957a829bb6c2ed2d4b32cfbb94 ===== */
/* 0042972c svrsock_send_rmtool */

ssize_t svrsock_send_rmtool(void *buf,size_t len)

{
  ssize_t send_ret;
  
  if (g_svrsock_fd < 1) {
    return -1;
  }
  send_ret = sendto(g_svrsock_rmtool_fd,buf,len,0,(sockaddr *)&g_svrsock_rmtool_peer_addr,0x10);
  return send_ret;
}



/* ===== UNIT END 0042972c_svrsock_send_rmtool ===== */
/* ===== UNIT BEGIN 0042978c_svrsock_receive_rmtool BYTES=439 SHA256=86a9ab5f4be49c7a8133220bf82e715e5aadb6022e121fd59dd57055644c2e10 ===== */
/* 0042978c svrsock_receive_rmtool */

ssize_t svrsock_receive_rmtool(void *buf,size_t len)

{
  ssize_t recv_ret;
  sockaddr peer_addr;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define addr_len (*( socklen_t (*)[3] )( __frame + 0 ))
  addr_len[0] = 0x10;
  if (g_svrsock_rmtool_fd < 1) {
    recv_ret = -1;
  }
  else {
    recv_ret = recvfrom(g_svrsock_rmtool_fd,buf,len,0,&peer_addr,addr_len);
  }
  return recv_ret;
}



/* ===== UNIT END 0042978c_svrsock_receive_rmtool ===== */
/* ===== UNIT BEGIN 0042f320_FUN_0042f320 BYTES=2276 SHA256=2dc72520496912914d003d0f635d9ee1742d6819ef1a7203df9a0eec8e95a9f8 ===== */
/* 0042f320 camera_get_vtm_channel (was FUN_0042f320) */
uint camera_get_vtm_channel(void) __asm__("FUN_0042f320");
uint camera_get_vtm_channel(void)

{
  uint area_id;
  uint auto_channel;
  undefined4 robot_id;
  uint area_mask;
  undefined4 area_class;
  
  if (g_camera_version != 0) {
    auto_channel = 0;
    if (g_camera_version == 1) {
      area_id = RobotState_GetArea();
      robot_id = sysparam_get_robotid();
      area_mask = 1 << (area_id & 0x1f);
      if (area_id < 8) {
        if ((area_mask & 0x81) == 0) {
          if ((area_mask & 0x48) == 0) {
            area_class = 0;
            if ((area_mask & 0x12) == 0) goto LAB_0042f4b8;
          }
          else {
            area_class = 1;
            robot_id = 0;
          }
        }
        else {
          area_class = 2;
          if (g_camera_country_code != 2) {
            if (g_camera_country_code != 1) goto LAB_0042f4b8;
            area_class = 1;
          }
        }
        auto_channel = robot_vtm_ch_get(area_class,robot_id);
      }
    }
    goto LAB_0042f4b8;
  }
  area_id = RobotState_GetArea();
  auto_channel = sysparam_get_robotid();
  if (area_id < 6) {
    if (area_id == 0) goto LAB_0042f3bc;
    if (auto_channel == 6) {
      auto_channel = 0xb;
      goto LAB_0042f4b8;
    }
    if (auto_channel == 0x10) {
      auto_channel = 0xc;
      goto LAB_0042f4b8;
    }
    if ((auto_channel - 1 & 0xff) < 5) goto LAB_0042f4b8;
    area_id = auto_channel - 5;
    if (4 < (auto_channel - 0xb & 0xff)) {
      auto_channel = 0;
      goto LAB_0042f4b8;
    }
  }
  else {
    if (area_id != 7) {
      auto_channel = 0;
      goto LAB_0042f4b8;
    }
LAB_0042f3bc:
    if (auto_channel == 6) {
      auto_channel = 0x12;
      goto LAB_0042f4b8;
    }
    if (auto_channel == 0x10) {
      auto_channel = 0xe;
      goto LAB_0042f4b8;
    }
    if ((auto_channel - 1 & 0xff) < 5) {
      area_id = auto_channel + 0xc;
    }
    else {
      if (4 < (auto_channel - 0xb & 0xff)) {
        auto_channel = 0;
        goto LAB_0042f4b8;
      }
      area_id = 0x1e - auto_channel;
    }
  }
  auto_channel = area_id & 0xff;
LAB_0042f4b8:
  area_id = (uint)g_camera_force_channel;
  if (g_camera_force_channel == 0xff) {
    area_id = auto_channel;
  }
  return area_id;
}



/* ===== UNIT END 0042f320_FUN_0042f320 ===== */
/* ===== UNIT BEGIN 0042f4e4_FUN_0042f4e4 BYTES=846 SHA256=df119c03f3b127891dbff3e7ddb47fc41ed56783baa2ab3b84343722d5eba116 ===== */
/* 0042f4e4 camera_send_vtm_channel (was FUN_0042f4e4) */
undefined4 camera_send_vtm_channel(void) __asm__("FUN_0042f4e4");
undefined4 camera_send_vtm_channel(void)

{
  undefined4 send_result;
  undefined1 sendcfg_buf [28];
  
  g_camera_setted_channel = camera_get_vtm_channel();
  protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
  if (g_camera_version == 0) {
    protocol_send_v0(sendcfg_buf,0x1300,&g_camera_setted_channel,1);
    g_camera_last_send_ms = get_systemtime_ms(1);
    send_result = 0;
  }
  else if (g_camera_version == 1) {
    protocol_sendcfg_attr(sendcfg_buf,2,500,1,2);
    protocol_sendcfg_version(sendcfg_buf,1);
    protocol_send(sendcfg_buf,0x1304,&g_camera_setted_channel,1);
    g_camera_last_send_ms = get_systemtime_ms(1);
    send_result = 1;
  }
  else {
    send_result = 0xffffffff;
  }
  return send_result;
}



/* ===== UNIT END 0042f4e4_FUN_0042f4e4 ===== */
/* ===== UNIT BEGIN 0042f5c4_camera_update_cur_channel BYTES=205 SHA256=b94399641154a70833f146e64bac30e1c21f0c0ae364848152955d12527a03f3 ===== */
/* 0042f5c4 camera_update_cur_channel */

undefined4 camera_update_cur_channel(char channel)

{
  if (g_camera_cur_channel == channel) {
    return 0;
  }
  g_camera_cur_channel = channel;
  return 1;
}



/* ===== UNIT END 0042f5c4_camera_update_cur_channel ===== */
/* ===== UNIT BEGIN 0042f5ec_camera_get_version BYTES=105 SHA256=8990bb87d2260b3cea241b00b27f1b201843e3d6918e093e1afa922264675b7c ===== */
/* 0042f5ec camera_get_version */

undefined4 camera_get_version(void)

{
  return g_camera_version;
}



/* ===== UNIT END 0042f5ec_camera_get_version ===== */
/* ===== UNIT BEGIN 0042f5fc_camera_get_cur_channel BYTES=117 SHA256=6ea253a420046ea97f8045ea42b2ae4e4dd1e9270387a91605721960585c637e ===== */
/* 0042f5fc camera_get_cur_channel */

undefined1 camera_get_cur_channel(void)

{
  return g_camera_cur_channel;
}



/* ===== UNIT END 0042f5fc_camera_get_cur_channel ===== */
/* ===== UNIT BEGIN 0042f60c_camera_update_channel BYTES=142 SHA256=a3ccf644df163ae2207c78f12892b6a8d1a5eb9ca27addf8659246bb2f9e98e5 ===== */
/* 0042f60c camera_update_channel */

void camera_update_channel(void)

{
  g_camera_setted_channel = camera_get_vtm_channel();
  return;
}



/* ===== UNIT END 0042f60c_camera_update_channel ===== */
/* ===== UNIT BEGIN 0042f630_camera_get_setted_channel BYTES=126 SHA256=cee763baac8c493f252a236ae583073b1eb884dd8b0db29f400a6e560c3e07bc ===== */
/* 0042f630 camera_get_setted_channel */

undefined1 camera_get_setted_channel(void)

{
  return g_camera_setted_channel;
}



/* ===== UNIT END 0042f630_camera_get_setted_channel ===== */
/* ===== UNIT BEGIN 0042f640_camera_online_process BYTES=110 SHA256=f1ebf6a6bb6d82d237054e90b76f8124b29cb16dd8aea47d25a16a868e885c02 ===== */
/* 0042f640 camera_online_process */

void camera_online_process(void)

{
  g_camera_state = 1;
  return;
}



/* ===== UNIT END 0042f640_camera_online_process ===== */
/* ===== UNIT BEGIN 0042f650_camera_offline_process BYTES=112 SHA256=287222c6b659cb039c58fb2239485367725400675209fe86412e5ffff7dba685 ===== */
/* 0042f650 camera_offline_process */

void camera_offline_process(void)

{
  g_camera_state = 0;
  return;
}



/* ===== UNIT END 0042f650_camera_offline_process ===== */
/* ===== UNIT BEGIN 0042f65c_camera_loop_handle BYTES=2404 SHA256=d78a04de05001b616006b40c55d9e1b87df7640d731e021a33389d7151eb67cc ===== */
/* 0042f65c camera_loop_handle */

void camera_loop_handle(void)

{
  uint now_ms;
  int send_status;
  char next_state;
  undefined1 sendcfg_buf [28];
  
  switch(g_camera_state + -1) {
  case '\0':
    g_camera_version = -1;
    g_camera_country_code = 0xff;
    g_camera_cur_channel = '\0';
    g_camera_setted_channel = '\0';
    protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
    protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
    protocol_sendcfg_version(sendcfg_buf,1);
    protocol_send(sendcfg_buf,0x1303,0,0);
    g_camera_init_tick_ms = get_systemtime_ms(1);
    next_state = '\x02';
    break;
  case '\x01':
    next_state = '\x03';
    if (g_camera_version != 1) {
      now_ms = get_systemtime_ms(1);
      if (now_ms <= g_camera_init_tick_ms + 2000U) {
        return;
      }
      g_camera_version = 0;
      send_status = sysparam_get_fun_en(1);
      if (send_status == 0) {
        next_state = '\x05';
      }
      else {
        next_state = '\x03';
      }
    }
    break;
  case '\x02':
    send_status = camera_send_vtm_channel();
    next_state = '\x01';
    if (send_status != -1) {
      send_status = get_systemtime_ms(1);
      g_camera_last_send_ms = send_status + 1000;
      goto LAB_0042f8d4;
    }
    break;
  case '\x03':
    now_ms = get_systemtime_ms(1);
    if (now_ms <= g_camera_last_send_ms + 1000U) {
      return;
    }
    g_camera_last_send_ms = get_systemtime_ms(1);
    protocol_sendcfg_receiver(sendcfg_buf,6,0,0);
    if (g_camera_version == 0) {
      protocol_send_v0(sendcfg_buf,0x1301,0,0);
      send_status = 0;
    }
    else if (g_camera_version == 1) {
      protocol_sendcfg_attr(sendcfg_buf,2,500,1,0);
      protocol_sendcfg_version(sendcfg_buf,1);
      protocol_send(sendcfg_buf,0x1305,&g_camera_setted_channel,1);
      send_status = 1;
    }
    else {
      send_status = -1;
    }
    if (send_status == -1) {
      g_camera_state = '\x01';
    }
    if (g_camera_cur_channel == g_camera_setted_channel) {
      return;
    }
    send_status = camera_send_vtm_channel();
    if (send_status == -1) {
      g_camera_state = 1;
      return;
    }
    return;
  case '\x04':
    send_status = sysparam_get_fun_en(1);
    if (send_status == 0) {
      return;
    }
LAB_0042f8d4:
    next_state = '\x04';
    break;
  default:
    goto switchD_0042f69c_default;
  }
  g_camera_state = next_state;
switchD_0042f69c_default:
  return;
}



/* ===== UNIT END 0042f65c_camera_loop_handle ===== */
/* ===== UNIT BEGIN 00431280_FUN_00431280 BYTES=360 SHA256=ae6ca6b8435d3af18215dfb106f5999e8d622f5b479e44f1d3d2b64aa4674ea4 ===== */
/* 00431280 wifi_decode_ssid (was FUN_00431280) */
void wifi_decode_ssid(int out_buf,int in_buf,int len) __asm__("FUN_00431280");
void wifi_decode_ssid(int out_buf,int in_buf,int len)

{
  int idx;
  
  for (idx = 0; idx != len; idx = idx + 1) {
    *(char *)(out_buf + idx) = *(char *)(in_buf + idx) + -3;
  }
  *(char *)(out_buf + idx) = '\0';
  return;
}



/* ===== UNIT END 00431280_FUN_00431280 ===== */
/* ===== UNIT BEGIN 0043136c_WIFI_Init BYTES=284 SHA256=3ae85348454b4f2f689b6d6a92ed6a31ea7dc5dc0336dd4f9167e5a3a7f05fc2 ===== */
/* 0043136c WIFI_Init */

int WIFI_Init(void)

{
  uint time_seed;
  int mutex_status;
  
  time_seed = time((time_t *)0x0);
  srand(time_seed);
  mutex_status = pthread_mutex_init((pthread_mutex_t *)&g_wifi_mutex,(pthread_mutexattr_t *)0x0);
  return -(uint)(mutex_status != 0);
}



/* ===== UNIT END 0043136c_WIFI_Init ===== */
/* ===== UNIT BEGIN 004313b0_WIFI_UpdateConnStat BYTES=2852 SHA256=e66820be3775ab4b1adec9dd679626c70b0fcbcead276ff16c25ebad2600beeb ===== */
/* 004313b0 WIFI_UpdateConnStat */

undefined4 WIFI_UpdateConnStat(void)

{
  int status;
  uint lock_status;
  size_t ssid_len;
  uint ssid_idx;
  undefined1 *p_scan_byte;
  undefined4 ssid_type;
  unsigned char __pad16[16]; unsigned char __frame[52];
#define link_info (*( undefined1 (*)[2] )( __frame + 0 ))
#define link_rate (*( undefined2 * )( __frame + 2 ))
#define ssid_buf (*( char (*)[40] )( __frame + 4 ))

  /* Link info byte 0 = RSSI, byte 1 = signal; the SSID string follows at +4. */
  status = wifi_get_link_info(link_info,0);
  if (status != 0) {
    return 0xfffffffe;
  }
  lock_status = pthread_mutex_trylock((pthread_mutex_t *)&g_wifi_mutex);
  if ((lock_status & 0xff) != 0) {
    return 0xffffffff;
  }
  g_wifi_cur_rssi = link_info[0];
  g_wifi_cur_signal = link_info[1];
  g_wifi_cur_rate = link_rate;
  ssid_len = strlen(&g_wifi_cur_ssid_buf);
  if ((ssid_len & 0xff) != 0) {
    status = strncmp(&g_wifi_cur_ssid_buf,ssid_buf,0x20);
    ssid_type = 0;
    if (status == 0) goto LAB_004315d0;
  }
  lock_status = 0;
  p_scan_byte = link_info;
  do {
    ssid_idx = lock_status & 0xff;
    if (p_scan_byte[4] == '\n') goto LAB_00431474;
    lock_status = lock_status + 1;
    p_scan_byte = link_info + lock_status;
  } while (lock_status != 0x20);
  ssid_idx = 0x1f;
LAB_00431474:
  ssid_buf[ssid_idx] = '\0';
  strncpy(&g_wifi_cur_ssid_buf,ssid_buf,0x20);
  g_wifi_cur_ssid_last = 0;
  status = strcmp(ssid_buf,"uNkNoWn1297nxiFwp2Lk");
  if (((status == 0) || (status = strcmp(ssid_buf,"unknown"), status == 0)) || (ssid_buf[0] == '\0')) {
    g_wifi_cur_ssid_type = 0;
    g_wifi_cur_rssi = 0;
    g_wifi_cur_signal = 0;
    g_wifi_cur_rate = 0;
  }
  else {
    status = strcmp(ssid_buf,rm_game_ssid_ext);
    if (status == 0) {
      status = RobotState_GetArea();
      ssid_type = 1;
      if (status != 1) goto LAB_0043150c;
    }
    else {
LAB_0043150c:
      status = strcmp(ssid_buf,rm_ready_ssid_ext);
      if ((status == 0) &&
         ((status = RobotState_GetArea(), status == 2 || (status = RobotState_GetArea(), status == 3))))
      {
        ssid_type = 2;
      }
      else {
        status = strcmp(ssid_buf,rm_game_unofficial_ssid_ext);
        if ((status == 0) && (status = RobotState_GetArea(), status == 4)) {
          ssid_type = 3;
        }
        else {
          status = strcmp(ssid_buf,rm_ready_unofficial_ssid_ext);
          ssid_type = 5;
          if (status == 0) {
            status = RobotState_GetArea();
            if ((status == 5) || (status = RobotState_GetArea(), status == 6)) {
              ssid_type = 4;
            }
            else {
              ssid_type = 5;
            }
          }
        }
      }
    }
    g_wifi_cur_ssid_type = ssid_type;
  }
  ssid_type = 1;
LAB_004315d0:
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return ssid_type;
}



/* ===== UNIT END 004313b0_WIFI_UpdateConnStat ===== */
/* ===== UNIT BEGIN 00431608_WIFI_GetSetupSsidType BYTES=117 SHA256=f73e8ff87a909c1772c2b050c7e9f6ec9d0e7f4cdb86171a2cee2c69d33abbc1 ===== */
/* 00431608 WIFI_GetSetupSsidType */

undefined4 WIFI_GetSetupSsidType(void)

{
  return g_wifi_setup_ssid_type;
}



/* ===== UNIT END 00431608_WIFI_GetSetupSsidType ===== */
/* ===== UNIT BEGIN 00431618_WIFI_GetCurConnSsidType BYTES=154 SHA256=8a5de584141f61b8117463fcc3d32ca584f51ce86275df541f3df7b0dead3de2 ===== */
/* 00431618 WIFI_GetCurConnSsidType */

undefined4 WIFI_GetCurConnSsidType(void)

{
  if (getenv("RM_WIFI")) return 1;
  return g_wifi_cur_ssid_type;
}



/* ===== UNIT END 00431618_WIFI_GetCurConnSsidType ===== */
/* ===== UNIT BEGIN 00431628_WIFI_GetCurSsid BYTES=104 SHA256=c1b40dcd3d65e90bae2130567ae7e6aa8463da2b635c32068924b1570ae82ea5 ===== */
/* 00431628 WIFI_GetCurSsid */

undefined * WIFI_GetCurSsid(void)

{
  return &g_wifi_cur_ssid_buf;
}



/* ===== UNIT END 00431628_WIFI_GetCurSsid ===== */
/* ===== UNIT BEGIN 00431634_WIFI_GetSetupSsid BYTES=104 SHA256=b28c2fcff5283ea53dffaca955e7faa99a0a341a87ab8a7e0b360bb3c3c4d2db ===== */
/* 00431634 WIFI_GetSetupSsid */

char * WIFI_GetSetupSsid(void)

{
  return g_wifi_setup_ssid_buf;
}



/* ===== UNIT END 00431634_WIFI_GetSetupSsid ===== */
/* ===== UNIT BEGIN 00431640_WIFI_GetCurRssi BYTES=98 SHA256=996c8f07b01b449b68b4c4eda6f98aac742addb0783b5e261fc940d506da507e ===== */
/* 00431640 WIFI_GetCurRssi */

undefined1 WIFI_GetCurRssi(void)

{
  return g_wifi_cur_rssi;
}



/* ===== UNIT END 00431640_WIFI_GetCurRssi ===== */
/* ===== UNIT BEGIN 00431650_WIFI_GetCurSignal BYTES=102 SHA256=7fed21080fceede3e043a9adcf68f8461afff56ba630fdf3afe388ee83efd8d6 ===== */
/* 00431650 WIFI_GetCurSignal */

int WIFI_GetCurSignal(void)

{
  return (int)g_wifi_cur_signal;
}



/* ===== UNIT END 00431650_WIFI_GetCurSignal ===== */
/* ===== UNIT BEGIN 00431660_WIFI_GetCurRate BYTES=98 SHA256=4fda6c4e450a2405206e420201683eddac30af535d9914cd0ae5cfcae05c9b56 ===== */
/* 00431660 WIFI_GetCurRate */

undefined2 WIFI_GetCurRate(void)

{
  return g_wifi_cur_rate;
}



/* ===== UNIT END 00431660_WIFI_GetCurRate ===== */
/* ===== UNIT BEGIN 00431670_WIFI_GetScanStatus BYTES=107 SHA256=15a7b9fe48c43765551a2776aaf028b6debb586fc0638024c8978554d580d60b ===== */
/* 00431670 WIFI_GetScanStatus */

undefined4 WIFI_GetScanStatus(void)

{
  return g_wifi_scan_status;
}



/* ===== UNIT END 00431670_WIFI_GetScanStatus ===== */
/* ===== UNIT BEGIN 00431680_WIFI_GetScanSsid BYTES=218 SHA256=828a976347429a1cd888448ad5aa8a8b9ff8191c9d143b952ba2ec7be2d0861c ===== */
/* 00431680 WIFI_GetScanSsid */

undefined1 * WIFI_GetScanSsid(uint ssid_index)

{
  if ((ssid_index & 0xff) < 0x10) {
    return &g_wifi_scan_ssid_buf + (ssid_index & 0xff) * 0x20;
  }
  return (undefined1 *)0x0;
}



/* ===== UNIT END 00431680_WIFI_GetScanSsid ===== */
/* ===== UNIT BEGIN 004316ac_WIFI_StartScanSsid BYTES=1918 SHA256=e84fd20b73c5e0e80a09dae50f5a9817f261faa5caf0b1dfa8f8058d7f725593 ===== */
/* 004316ac WIFI_StartScanSsid */

void WIFI_StartScanSsid(void)

{
  uint scan_len;
  uint entry_len;
  char *p_ssid_cursor;
  int entry_offset;
  uint ssid_count;
  uint scan_idx;
  uint next_entry_len;
  unsigned char __pad16[16]; unsigned char __frame[536];
#define scan_raw_buf (*( char (*)[528] )( __frame + 0 ))
  char test_ssid_buf [24];
  
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_scan_status = 1;
  p_ssid_cursor = &g_wifi_scan_ssid_buf;
  do {
    p_ssid_cursor = strcpy(p_ssid_cursor,"...");
    p_ssid_cursor = p_ssid_cursor + 0x20;
  } while (p_ssid_cursor != g_wifi_setup_ssid_buf);
  if (g_wifi_scan_test_mode == 0) {
    scan_len = wifi_scan_ssid(scan_raw_buf,0x210);
  }
  else {
    memcpy(test_ssid_buf,"Test1\r\nTest2\r\nTest3\r\n",0x16);
    strncpy(scan_raw_buf,test_ssid_buf,0x210);
    scan_len = strlen(test_ssid_buf);
  }
  if ((int)scan_len < 1) {
    strcpy(&g_wifi_scan_ssid_buf,"something wrong.");
  }
  else {
    ssid_count = 0;
    p_ssid_cursor = scan_raw_buf;
    entry_len = 0;
    for (scan_idx = 0; scan_idx < (scan_len & 0xffff); scan_idx = scan_idx + 1 & 0xff) {
      entry_offset = ssid_count * 0x20;
      if (*p_ssid_cursor == '\n') {
        ssid_count = ssid_count + 1 & 0xff;
        (&g_wifi_scan_ssid_buf)[entry_offset + entry_len] = 0;
        if (0xf < ssid_count) goto LAB_00431830;
        next_entry_len = 0;
      }
      else {
        next_entry_len = entry_len + 1 & 0xff;
        (&g_wifi_scan_ssid_buf)[entry_offset + entry_len] = *p_ssid_cursor;
        if (0x1f < next_entry_len) {
          next_entry_len = 0x1f;
        }
      }
      p_ssid_cursor = p_ssid_cursor + 1;
      entry_len = next_entry_len;
    }
    if (entry_len < 0x20) {
      (&g_wifi_scan_ssid_buf)[ssid_count * 0x20 + entry_len] = 0;
    }
  }
LAB_00431830:
  g_wifi_scan_status = 2;
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return;
}



/* ===== UNIT END 004316ac_WIFI_StartScanSsid ===== */
/* ===== UNIT BEGIN 0043185c_wifi_info_init BYTES=396 SHA256=84c733a5f2675963a1f93593cff3b8f96e987dfa53ea53db0385dd5e729bc3b7 ===== */
/* 0043185c wifi_info_init */

void wifi_info_init(void)

{
  wifi_decode_ssid(rm_game_ssid_ext,rm_game_ssid,0xc);
  wifi_decode_ssid(rm_ready_ssid_ext,"UP0UHDG\\0DUHD",0xd);
  wifi_decode_ssid(rm_game_ssid_passwd_ext,&rm_game_ssid_passwd,8);
  wifi_decode_ssid(rm_game_unofficial_ssid_ext,"JdphbDS",7);
  wifi_decode_ssid(rm_ready_unofficial_ssid_ext,&rm_ready_unofficial_ssid,8);
  return;
}



/* ===== UNIT END 0043185c_wifi_info_init ===== */
/* ===== UNIT BEGIN 004318e4_wifi_info_encode_show BYTES=88 SHA256=af082a1cc389dd1705ddfc4cc52f0162ee5abb8e6e2672923ee31efeadfc608e ===== */
/* 004318e4 wifi_info_encode_show */

void wifi_info_encode_show(void)

{
  return;
}



/* ===== UNIT END 004318e4_wifi_info_encode_show ===== */
/* ===== UNIT BEGIN 004318ec_wifi_scan_ssid_test_set BYTES=145 SHA256=e95968f19f6807037e7914ed0a0c73e91bdd3d280de01121b9e29f29439fc72d ===== */
/* 004318ec wifi_scan_ssid_test_set */

void wifi_scan_ssid_test_set(undefined4 test_mode)

{
  g_wifi_scan_test_mode = test_mode;
  return;
}



/* ===== UNIT END 004318ec_wifi_scan_ssid_test_set ===== */
/* ===== UNIT BEGIN 00431978_WIFI_ConnToSsidType BYTES=1682 SHA256=480af07a423afbf1d414ff6fbf997f489d4213493a6c8161c0bf393c9fb339fe ===== */
/* 00431978 WIFI_ConnToSsidType */

void WIFI_ConnToSsidType(uint ssid_type)

{
  int robot_id;
  undefined1 *p_ssid_or_passwd;
  int retry_count;
  char dhcp_name_buf [36];
  
  if (ssid_type - 1 < 4) {
    enter_game_area();
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_cur_rssi = 0;
  g_wifi_setup_ssid_type = ssid_type;
  switch(ssid_type & 0xff) {
  case 0:
    strcpy(g_wifi_setup_ssid_buf,"uNkNoWn1297nxiFwp2Lk");
    p_ssid_or_passwd = "whatever";
    goto LAB_00431a58;
  case 1:
    p_ssid_or_passwd = rm_game_ssid_ext;
    break;
  case 2:
    p_ssid_or_passwd = rm_ready_ssid_ext;
    break;
  case 3:
    p_ssid_or_passwd = rm_game_unofficial_ssid_ext;
    goto LAB_00431a48;
  case 4:
    p_ssid_or_passwd = rm_ready_unofficial_ssid_ext;
LAB_00431a48:
    strcpy(g_wifi_setup_ssid_buf,p_ssid_or_passwd);
    p_ssid_or_passwd = "rmRM12345678";
    goto LAB_00431a58;
  default:
    pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
    return;
  }
  strcpy(g_wifi_setup_ssid_buf,p_ssid_or_passwd);
  p_ssid_or_passwd = rm_game_ssid_passwd_ext;
LAB_00431a58:
  wifi_connect_ssid(g_wifi_setup_ssid_buf,p_ssid_or_passwd,1);
  retry_count = 0x14;
  robot_id = sysparam_get_robotid();
  snprintf(dhcp_name_buf,0x20,"Robot_%d",robot_id);
  wifi_set_ip_dhcp(dhcp_name_buf);
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  while ((ssid_type != g_wifi_cur_ssid_type && (ssid_type != 0))) {
    retry_count = retry_count + -1;
    WIFI_UpdateConnStat();
    g_wifi_cur_rssi = 0;
    sleepms(0x32);
    if (retry_count == 0) {
      return;
    }
  }
  gettimeofday((timeval *)&g_wifi_ssid_check_sec,(__timezone_ptr_t)0x0);
  return;
}



/* ===== UNIT END 00431978_WIFI_ConnToSsidType ===== */
/* ===== UNIT BEGIN 00431b84_WIFI_ConnToCostomerSsid BYTES=566 SHA256=64a83028d56fbb5bb9f150cd1fe026d0cc180efdb82ee75499a3de40047a7e7b ===== */
/* 00431b84 WIFI_ConnToCostomerSsid */

void WIFI_ConnToCostomerSsid(char *ssid)

{
  int robot_id;
  char dhcp_name_buf [36];
  
  enter_custom_area();
  pthread_mutex_lock((pthread_mutex_t *)&g_wifi_mutex);
  g_wifi_setup_ssid_type = 5;
  strncpy(g_wifi_setup_ssid_buf,ssid,0x1f);
  g_wifi_setup_ssid_last = 0;
  wifi_connect_ssid(g_wifi_setup_ssid_buf,"12345678",0);
  robot_id = sysparam_get_robotid();
  snprintf(dhcp_name_buf,0x20,"Robot_%d",robot_id);
  wifi_set_ip_dhcp(dhcp_name_buf);
  pthread_mutex_unlock((pthread_mutex_t *)&g_wifi_mutex);
  return;
}



/* ===== UNIT END 00431b84_WIFI_ConnToCostomerSsid ===== */
/* ===== UNIT BEGIN 004396b0_wifi_event_catch_deamon BYTES=2022 SHA256=7c3db965aa69fd67739b251e327214c8bb1daec3d582ee5ec75ee34326afcaba ===== */
/* 004396b0 wifi_event_catch_deamon */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

/* WARNING: Removing unreachable block (ram,0x00439790) */

void wifi_event_catch_deamon(void)

{
  longlong event_time_ms;
  int event_reason;
  FILE *iw_pipe;
  char *match_ptr;
  size_t reason_len;
  undefined **reason_entry;
  char *reason_str;
  char line_buf [512];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define tv_now (*( timeval * )( __frame + 0 ))
#define reason_value (*( int (*)[2] )( __frame + 8 ))

  iw_pipe = popen("iw event","r");
  event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
  event_reason = g_wifi_auth_status;
LAB_00439714:
  do {
    do {
      g_wifi_auth_status = event_reason;
      g_wifi_event_time_ms_hi = (undefined4)((ulonglong)event_time_ms >> 0x20);
      g_wifi_event_time_ms_lo = (undefined4)event_time_ms;
      match_ptr = fgets(line_buf,0x200,iw_pipe);
      event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
      event_reason = g_wifi_auth_status;
    } while (match_ptr == (char *)0x0);
    reason_value[0] = 0;
    reason_entry = &p_wifi_event_reason_table;
    do {
      event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
      event_reason = g_wifi_auth_status;
      if (reason_entry == (undefined **)&k_sha256_round_constants) goto LAB_00439714;
      reason_str = *reason_entry;
      match_ptr = strstr(line_buf,reason_str);
      reason_entry = reason_entry + 1;
    } while (match_ptr == (char *)0x0);
    reason_len = strlen(reason_str);
    sscanf(match_ptr + reason_len,"%d",reason_value);
    event_time_ms = CONCAT44(g_wifi_event_time_ms_hi,g_wifi_event_time_ms_lo);
    event_reason = reason_value[0];
    if (reason_value[0] == 0) {
      gettimeofday(&tv_now,(__timezone_ptr_t)0x0);
      event_time_ms = (longlong)tv_now.tv_sec * 1000 + (longlong)(tv_now.tv_usec / 1000);
      event_reason = reason_value[0];
    }
  } while( true );
}



/* ===== UNIT END 004396b0_wifi_event_catch_deamon ===== */
/* ===== UNIT BEGIN 004397d4_wifi_get_ip BYTES=634 SHA256=8d682976b96628a98bc46f2dfc692be8ff9835c2e9715cb3c4bcce3066bb4124 ===== */
/* 004397d4 wifi_get_ip */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_ip(void *ip_out)

{
  undefined4 status;
  int sock_fd;
  int ioctl_ret;
  char ifreq_buf [20];
  undefined1 ip_addr [12];
  
  if ((ip_out == (void *)0x0) || (sock_fd = socket(2,1,0), sock_fd < 0)) {
    status = 0xffffffff;
  }
  else {
    memset(ifreq_buf,0,0x20);
    strcpy(ifreq_buf,"wlan0");
    ioctl_ret = ioctl(sock_fd,0x8915,ifreq_buf);
    status = 0xffffffff;
    if (-1 < ioctl_ret) {
      status = 0;
      memcpy(ip_out,ip_addr,4);
    }
    close(sock_fd);
  }
  return status;
}



/* ===== UNIT END 004397d4_wifi_get_ip ===== */
/* ===== UNIT BEGIN 00439880_wifi_set_ip BYTES=412 SHA256=d875b27fd9599d6491bbe8532c686f365659ba14890c91eacce81c17aa87eee2 ===== */
/* 00439880 wifi_set_ip */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_set_ip(char *ip_str)

{
  char *cmd;
  char cmd_buf [128];
  
  if (ip_str == (char *)0x0) {
    cmd = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(cmd_buf,0,0x80);
    sprintf(cmd_buf,"ifconfig wlan0 %s",ip_str);
    cmd = cmd_buf;
  }
  fix_system(cmd);
  return;
}



/* ===== UNIT END 00439880_wifi_set_ip ===== */
/* ===== UNIT BEGIN 004398e0_wifi_set_ip_dhcp BYTES=459 SHA256=7dbd86a3ef57548f31c4a59d84fe65312445bfb806d8e7c30c33315b9bf73aa7 ===== */
/* 004398e0 wifi_set_ip_dhcp */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_set_ip_dhcp(char *hostname)

{
  char *cmd;
  char cmd_buf [128];
  
  if (hostname == (char *)0x0) {
    cmd = "udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R";
  }
  else {
    memset(cmd_buf,0,0x80);
    snprintf(cmd_buf,0x80,"udhcpc -b -i wlan0 -t 1 -T 1 -A 1 -R -H %s",hostname);
    cmd = cmd_buf;
  }
  fix_system(cmd);
  return;
}



/* ===== UNIT END 004398e0_wifi_set_ip_dhcp ===== */
/* ===== UNIT BEGIN 00439944_wifi_get_mac BYTES=641 SHA256=2ef47903ce0dd2f1ad6c09abe5e3f9f248d10f5c09e8d195b1cd9b134b01d9d4 ===== */
/* 00439944 wifi_get_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_mac(void *mac_out)

{
  undefined4 status;
  int sock_fd;
  int ioctl_ret;
  char ifreq_buf [18];
  undefined1 mac_addr [14];
  
  if ((mac_out == (void *)0x0) || (sock_fd = socket(2,1,0), sock_fd < 0)) {
    status = 0xffffffff;
  }
  else {
    memset(ifreq_buf,0,0x20);
    strcpy(ifreq_buf,"wlan0");
    ioctl_ret = ioctl(sock_fd,0x8927,ifreq_buf);
    status = 0xffffffff;
    if (-1 < ioctl_ret) {
      status = 0;
      memcpy(mac_out,mac_addr,6);
    }
    close(sock_fd);
  }
  return status;
}



/* ===== UNIT END 00439944_wifi_get_mac ===== */
/* ===== UNIT BEGIN 004399f0_wifi_set_mac BYTES=909 SHA256=1c8b898e0643bbaed0a949f85f7c6087bfcba10d515b093cd27d51e451a6b989 ===== */
/* 004399f0 wifi_set_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

int wifi_set_mac(char *mac_str,char persist)

{
  int status;
  undefined1 read_buf [128];
  char cmd_buf [132];
  
  if (mac_str != (char *)0x0) {
    memset(cmd_buf,0,0x80);
    memset(read_buf,0,0x80);
    if (persist == '\0') {
      fix_system("ifconfig wlan0 down");
      sprintf(cmd_buf,"ifconfig wlan0 hw ether %s",mac_str);
      fix_system(cmd_buf);
      fix_system("ifconfig wlan0 up");
      return 0;
    }
    memset(cmd_buf,0,0x80);
    sprintf(cmd_buf,"fw_setenv macaddr %s",mac_str);
    fix_system(cmd_buf);
    strcpy(cmd_buf,"fw_printenv|grep \'macaddr\'|awk -F \'=\' \'{print $2}\'");
    status = get_popen_result(cmd_buf,read_buf,0x80,1);
    if (-1 < status) {
      status = memcmp(read_buf,mac_str,0x11);
      return -(uint)(status != 0);
    }
  }
  return -1;
}



/* ===== UNIT END 004399f0_wifi_set_mac ===== */
/* ===== UNIT BEGIN 00439af8_wifi_scan_ssid BYTES=769 SHA256=849da3eed348f84df9b01483742504922633fc104e9471296b181354746d1909 ===== */
/* 00439af8 wifi_scan_ssid */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_scan_ssid(int scan_out,undefined2 scan_out_size)

{
  undefined4 status;
  char cmd_buf [516];
  
  if (scan_out == 0) {
    status = 0xffffffff;
  }
  else {
    memset(cmd_buf,0,0x200);
    sprintf(cmd_buf,
            "iwinfo wlan0 scan | grep -E \"SSID|Qua\" | sed  -e \'$!N;s/n\\n//\' -e \'s/\"\\n//\' -e \'/unknow/d\'   -e \'/RM-....-AREA/d\'  -e \'/RM-.....-AREA/d\' -e \'s/ESSID: \"//\' -e \'s/Si.*ty://\' -e \'s:/70::\' | awk \'{printf \"%%d %%s\\n\",$2,$1}\' | sort -r | awk \'{printf \"%%s\\n\",$2}\'|sed \'%d,$d\'"
            ,0x11);
    status = get_popen_result(cmd_buf,scan_out,scan_out_size,1);
  }
  return status;
}



/* ===== UNIT END 00439af8_wifi_scan_ssid ===== */
/* ===== UNIT BEGIN 00439b6c_wifi_connect_ssid BYTES=2759 SHA256=545071e8d392eb91d8738035839816293b398bce6c405eaa8b0e18f87c0b4a5d ===== */
/* 00439b6c wifi_connect_ssid */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_connect_ssid(char *ssid,char *psk,char scan_ssid)

{ extern void dbgv(const char*,unsigned); unsigned expected_ra;
  undefined4 status;
  char cmd_buf [512];
  
  { __asm__ volatile("move %0,$31":"=r"(expected_ra)); }
  if (getenv("RM_WATCH")) { unsigned sa; __asm__ volatile("move %0,$30":"=r"(sa)); dbgv("ws",sa + 620); while(access("/tmp/watch_go",0)!=0) sleepus(10000); }
  if ((ssid == (char *)0x0) || (psk == (char *)0x0)) {
    status = 0xffffffff;
  }
  else {
    if (iw_enevt_thread_tidp == 0) {
      dbgv("pcreate",(unsigned)(wifi_event_catch_deamon)), pthread_create((pthread_t *)&iw_enevt_thread_tidp,(pthread_attr_t *)0x0,
                     wifi_event_catch_deamon,(void *)0x0);
    }
    gettimeofday((timeval *)&g_wifi_connect_begin_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g1",r); }
    memset(cmd_buf,0,0x200); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_ms",r); }
    sprintf(cmd_buf,
            "%s;%s;%s;echo \"network={\n                     scan_ssid=%d\n                     key_mgmt=WPA-PSK\n                     proto=RSN WPA\n                     pairwise=CCMP TKIP\n                     ssid=\\\"%s\\\"\n                     psk=\\\"%s\\\"\n                     }\" > /tmp/RM-wpa.conf&&%s"
            ,"killall -q  wpa_supplicant;killall -q  udhcpc","rm /tmp/RM-wpa.conf",
            "touch /tmp/RM-wpa.conf",(int)scan_ssid,ssid,psk,
            "wpa_supplicant -B -D nl80211 -i wlan0 -c /tmp/RM-wpa.conf");
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra) dbgv("wc_spr",r); dbgv("wc_len",strlen(cmd_buf)); }
    { unsigned r; __asm__ volatile("lw %0,-620($30)":"=r"(r)); dbgv("wc_pre",r); }
    fix_system(cmd_buf); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_fx",r); }
    { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra) dbgv("wc_fix",r); }
    gettimeofday((timeval *)&g_wifi_connect_end_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g2",r); }
    gettimeofday((timeval *)&g_wifi_udhcp_begin_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g3",r); }
    gettimeofday((timeval *)&g_wifi_udhcp_end_sec,(__timezone_ptr_t)0x0); { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); dbgv("wc_g4",r); }
    g_wifi_connect_done = 1;
    g_wifi_auth_status = 0xff;
    status = 0;
  }
  { unsigned r; __asm__ volatile("lw %0,620($30)":"=r"(r)); if(r!=expected_ra){ dbgv("wc_ret",r); dbgv("wc_exp",expected_ra);} } return status;
}



/* ===== UNIT END 00439b6c_wifi_connect_ssid ===== */
/* ===== UNIT BEGIN 00439c98_wifi_get_link_info_pre BYTES=294 SHA256=ef91dab80e808ff2532784fef978dcf2bde6521d1f1c64bf0f4a502dd7b2910c ===== */
/* 00439c98 wifi_get_link_info_pre */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void wifi_get_link_info_pre(void)

{
  undefined1 tmp_buf [132];
  
  memset(tmp_buf,0,0x80);
  get_popen_result("iwinfo > /tmp/wifi.info",tmp_buf,0x80,0);
  return;
}



/* ===== UNIT END 00439c98_wifi_get_link_info_pre ===== */
/* ===== UNIT BEGIN 00439cd8_wifi_get_link_info BYTES=2050 SHA256=614a82613a115e68cb0369c1a48e180ea586fb17a7cdaa418a824addf5a86f35 ===== */
/* 00439cd8 wifi_get_link_info */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 wifi_get_link_info(undefined1 *link_info,char refresh)

{
  undefined4 status;
  int cmd_result;
  char val_buf [31];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define ssid_end (*( undefined1 * )( __frame + 0 ))
  char cmd_buf [132];
  
  memset(cmd_buf,0,0x80);
  memset(val_buf,0,0x80);
  status = 0xffffffff;
  if (link_info != (undefined1 *)0x0) {
    if (refresh != '\0') {
      memset(cmd_buf,0,0x80);
      strcpy(cmd_buf,"iwinfo > /tmp/wifi.info");
      fix_system(cmd_buf);
    }
    memset(cmd_buf,0,0x80);
    strcpy(cmd_buf,
           "grep -i link /tmp/wifi.info| awk \'{print $6}\' | awk -F \"\\/\" \'{print $1}\' ");
    cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
    status = 0xfffffffe;
    if (0 < cmd_result) {
      cmd_result = atoi(val_buf);
      *link_info = (char)cmd_result;
      memset(cmd_buf,0,0x80);
      strcpy(cmd_buf,"grep -i Signal /tmp/wifi.info| awk \'{print $2}\'");
      cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
      status = 0xfffffffd;
      if (0 < cmd_result) {
        cmd_result = atoi(val_buf);
        link_info[1] = (char)cmd_result;
        memset(cmd_buf,0,0x80);
        strcpy(cmd_buf,
               "grep -i ssid /tmp/wifi.info| sed -e \"s/\\\"//g\" -e \"s/wlan.*SSID: //\" ");
        cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
        if (0 < cmd_result) {
          ssid_end = 0;
          memset(link_info + 4,0,0x20);
          strcpy(link_info + 4,val_buf);
        }
        memset(cmd_buf,0,0x80);
        strcpy(cmd_buf,"grep -i \"Bit Rate\" /tmp/wifi.info| awk \'{print $3}\' ");
        cmd_result = get_popen_result(cmd_buf,val_buf,0x80,0);
        if (cmd_result < 1) {
          status = 0xfffffffc;
        }
        else {
          cmd_result = atoi(val_buf);
          *(short_u *)(link_info + 2) = (short)cmd_result;
          status = 0;
        }
      }
    }
  }
  return status;
}



/* ===== UNIT END 00439cd8_wifi_get_link_info ===== */
/* ===== UNIT BEGIN 00439e98_wifi_throughput_test BYTES=571 SHA256=05aeb6fecda2c0698172071797abc91c52dc99e3831c52090aee8ad40112bf10 ===== */
/* 00439e98 wifi_throughput_test */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

uint wifi_throughput_test(char *server_ip)

{
  int cmd_result;
  uint mbps;
  char cmd_buf [128];
  char val_buf [132];
  
  if (server_ip == (char *)0x0) {
    return 0;
  }
  sprintf(cmd_buf,"iperf -c %s -t 1|grep Mbits|awk \'{print $8}\'",server_ip);
  memset(val_buf,0,0x80);
  cmd_result = get_popen_result(cmd_buf,val_buf,0x80,1);
  mbps = 0;
  if (0 < cmd_result) {
    mbps = atoi(val_buf);
    mbps = mbps & 0xffff;
  }
  return mbps;
}



/* ===== UNIT END 00439e98_wifi_throughput_test ===== */
/* ===== UNIT BEGIN 0043a078_wifi_get_auth_status BYTES=1095 SHA256=3596de32db34991b67d63018d259f1fc31aff96ed804d0cd3336fcfdff3cd9ce ===== */
/* 0043a078 wifi_get_auth_status */
/* Renamed: lVar1 -> now_ms, iVar2 -> auth_status, uVar3 -> elapsed_ms, uVar4 -> now_lo, local_10 -> wifi_auth_timeval */
#define k_wifi_auth_max_age_ms 10000
#define k_wifi_auth_status_valid 0xfe

/* WARNING: Removing unreachable block (ram,0x0043a0c8) */

int wifi_get_auth_status(void)

{
  longlong now_ms;
  int auth_status;
  uint elapsed_ms;
  uint now_lo;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define wifi_auth_timeval (*( timeval * )( __frame + 0 )) /* was local_10 */
  auth_status = g_wifi_auth_status;
  if (g_wifi_auth_status == 0) {
    gettimeofday(&wifi_auth_timeval,(__timezone_ptr_t)0x0);
    now_ms = (longlong)wifi_auth_timeval.tv_sec * 1000 + (longlong)(wifi_auth_timeval.tv_usec / 1000);
    now_lo = (uint)now_ms;
    elapsed_ms = now_lo - g_wifi_event_time_ms_lo;
    if (((int)((ulonglong)now_ms >> 0x20) - g_wifi_event_time_ms_hi != (uint)(now_lo < elapsed_ms)) ||
       (auth_status = k_wifi_auth_status_valid, k_wifi_auth_max_age_ms < elapsed_ms)) {
      auth_status = 0;
    }
  }
  return auth_status;
}



/* ===== UNIT END 0043a078_wifi_get_auth_status ===== */
