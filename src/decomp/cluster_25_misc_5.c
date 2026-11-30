/* Cluster: misc_5
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0043f2ec_set_serverport BYTES=149 SHA256=b0521e4bf627e0178fb4a6ea7ffb0212864849a04bb0c1d4083723f666a56c9c ===== */
/* 0043f2ec set_serverport */
/* Renamed: param_1 -> port */

void set_serverport(undefined1 port)

{
  g_protocol_server_port = port;
  return;
}



/* ===== UNIT END 0043f2ec_set_serverport ===== */
/* ===== UNIT BEGIN 00440a40_FUN_00440a40 BYTES=1505 SHA256=02469a4216888a59a0d429f3b131a86cd412691f709bde2e14e710b691a718eb ===== */
/* 00440a40 aes_key_expansion (was FUN_00440a40) */

#define k_aes128_schedule_words 0x2c /* AES-128 expanded key words (44) */
void aes_key_expansion(undefined1 *round_keys,undefined1 *key) __asm__("FUN_00440a40");
void aes_key_expansion(undefined1 *round_keys,undefined1 *key)

{
  int copy_idx;
  uint word_idx;
  undefined1 *p_byte;
  byte *p_prev_word;
  byte b_word3;
  byte b_word2;
  uint prev_b1;
  byte b_word1;
  byte b_word0;
  
  /* Copy the 16-byte key, then expand to 44 schedule words. */
  copy_idx = 0;
  p_byte = round_keys;
  do {
    copy_idx = copy_idx + 1;
    *p_byte = *key;
    p_byte[1] = key[1];
    p_byte[2] = key[2];
    p_byte[3] = key[3];
    p_byte = p_byte + 4;
    key = key + 4;
  } while (copy_idx != 4);
  word_idx = 4;
  p_prev_word = round_keys + 0xc;
  do {
    b_word0 = *p_prev_word;
    b_word1 = p_prev_word[1];
    prev_b1 = (uint)b_word1;
    b_word2 = p_prev_word[2];
    b_word3 = p_prev_word[3];
    if ((word_idx & 3) == 0) {
      b_word1 = (&k_aes_sbox)[b_word2];
      b_word2 = (&k_aes_sbox)[b_word3];
      b_word3 = (&k_aes_sbox)[b_word0];
      b_word0 = (&k_aes_sbox)[prev_b1] ^ (&k_aes_rcon_table)[word_idx >> 2];
    }
    word_idx = word_idx + 1;
    p_prev_word[4] = b_word0 ^ p_prev_word[-0xc];
    p_prev_word[5] = b_word1 ^ p_prev_word[-0xb];
    p_prev_word[6] = b_word2 ^ p_prev_word[-10];
    p_prev_word[7] = b_word3 ^ p_prev_word[-9];
    p_prev_word = p_prev_word + 4;
  } while (word_idx != k_aes128_schedule_words);
  return;
}



/* ===== UNIT END 00440a40_FUN_00440a40 ===== */
/* ===== UNIT BEGIN 00440b30_FUN_00440b30 BYTES=844 SHA256=04461fcac7e50a7b551512d959af4e55482578fee223ef66d0b04983aa775b1a ===== */
/* 00440b30 aes_add_round_key (was FUN_00440b30) */
void aes_add_round_key(int round,int state,int round_keys) __asm__("FUN_00440b30");
void aes_add_round_key(int round,int state,int round_keys)

{
  int byte_offset;
  int byte_col;
  byte *p_state_byte;
  int key_base;
  byte *p_key_byte;
  
  /* state ^= round_keys[round]: 4x4 byte-wise XOR at 16-byte round-key stride. */
  round_keys = round_keys + round * 0x10;
  byte_offset = 0;
  key_base = round_keys;
  do {
    byte_col = 0;
    do {
      p_state_byte = (byte *)(state + byte_offset + byte_col);
      p_key_byte = (byte *)(key_base + byte_col);
      byte_col = byte_col + 1;
      *p_state_byte = *p_key_byte ^ *p_state_byte;
    } while (byte_col != 4);
    byte_offset = byte_offset + 4;
    key_base = byte_offset + round_keys;
  } while (byte_offset != 0x10);
  return;
}



/* ===== UNIT END 00440b30_FUN_00440b30 ===== */
/* ===== UNIT BEGIN 00440fd8_sleepms BYTES=734 SHA256=54ca5d4df49c31357a3da7c15d710cc20e7a1c085ee173f571e1e31ff024fb4b ===== */
/* 00440fd8 sleepms */

#define k_msec_per_sec 1000 /* milliseconds per second */
#define k_errno_eintr 4 /* EINTR: retry select() */

/* WARNING: Removing unreachable block (ram,0x00440fe4) */

void sleepms(uint msecs)

{
  int rc;
  int_u *p_errno;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define sleep_ts (*( timeval * )( __frame + 0 ))
  /* select() timeout: convert milliseconds into a timeval. */
  sleep_ts.tv_sec = msecs / k_msec_per_sec;
  sleep_ts.tv_usec = (msecs % k_msec_per_sec) * k_msec_per_sec;
  do {
    rc = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&sleep_ts);
    if (-1 < rc) {
      return;
    }
    p_errno = __errno_location();
  } while (*p_errno == k_errno_eintr);
  return;
}



/* ===== UNIT END 00440fd8_sleepms ===== */
/* ===== UNIT BEGIN 00441068_sleeps BYTES=500 SHA256=e133e3ab1e5e242cb54238bf91576e4d86cc32efff9bb0e0c25303825a0085e0 ===== */
/* 00441068 sleeps */

#define k_errno_eintr 4 /* EINTR: retry select() */

void sleeps(__time_t seconds)

{
  int rc;
  int_u *p_errno;
  unsigned char __pad16[16]; unsigned char __frame[16];
#define sleep_ts (*( timeval * )( __frame + 0 ))
  sleep_ts.tv_usec = 0;
  sleep_ts.tv_sec = seconds;
  do {
    rc = select(0,(fd_set *)0x0,(fd_set *)0x0,(fd_set *)0x0,&sleep_ts);
    if (-1 < rc) {
      return;
    }
    p_errno = __errno_location();
  } while (*p_errno == k_errno_eintr);
  return;
}



/* ===== UNIT END 00441068_sleeps ===== */
/* ===== UNIT BEGIN 004410d4_get_systemtime BYTES=514 SHA256=317ae05df7c19a9bc71a4282c772f4f306a614ef3a354e53b8e80cfa65a447d2 ===== */
/* 004410d4 get_systemtime */

#define k_nsec_per_usec 1000 /* nanoseconds per microsecond */

/* WARNING: Removing unreachable block (ram,0x00441104) */

void get_systemtime(clockid_t clock_id,__time_t *ts_out)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_ts (*( timespec * )( __frame + 0 ))
  /* Return seconds + microseconds since the given clock's epoch. */
  clock_gettime(clock_id,&now_ts);
  *ts_out = now_ts.tv_sec;
  ts_out[1] = now_ts.tv_nsec / k_nsec_per_usec;
  return;
}



/* ===== UNIT END 004410d4_get_systemtime ===== */
/* ===== UNIT BEGIN 00441120_get_systemtime_ms BYTES=518 SHA256=404b7d91eb98ab3d51b52537afe35de806b1b6002e914f3aa26d6996edf19162 ===== */
/* 00441120 get_systemtime_ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int get_systemtime_ms(undefined4 clock_id)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))

  /* Truncated 32-bit millisecond timestamp. */
  get_systemtime(clock_id,&sec);
  return sec * k_msec_per_sec + usec / k_msec_per_sec;
}



/* ===== UNIT END 00441120_get_systemtime_ms ===== */
/* ===== UNIT BEGIN 0044116c_get_systemtime_64ms BYTES=615 SHA256=14a031c7b687d80432479e53e6a98dc453a4c1699dca546a6be2ffcf8336303a ===== */
/* 0044116c get_systemtime_64ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */

/* WARNING: Removing unreachable block (ram,0x0044118c) */

undefined4 get_systemtime_64ms(undefined4 clock_id)

{
  unsigned char __pad16[16]; unsigned char __frame[1020];
#define sec (*( int_u * )( __frame + 0 ))
#define usec (*( int_u * )( __frame + 4 ))

  /* Millisecond timestamp; the high 32 bits are returned (64-bit intermediate). */
  get_systemtime(clock_id,&sec);
  return (int)((ulonglong)((longlong)sec * k_msec_per_sec + (longlong)(usec / k_msec_per_sec)) >> 0x20);
}



/* ===== UNIT END 0044116c_get_systemtime_64ms ===== */
/* ===== UNIT BEGIN 00441274_sleepms_until BYTES=502 SHA256=913692faa913576e58be006303fecf61f754c499e6b48dc7db07532d229350f6 ===== */
/* 00441274 sleepms_until */

#define k_usec_per_msec 1000 /* microseconds per millisecond */

void sleepms_until(undefined4 clock_id,int_u *start_ts,int target_ms)

{
  int elapsed_us;
  uint remaining_us;
  
  /* Sleep for the remaining time until target_ms, then refresh start_ts. */
  elapsed_us = get_timediff_us(clock_id,start_ts);
  remaining_us = target_ms * k_usec_per_msec - elapsed_us;
  sleepus(remaining_us & (int)~remaining_us >> 0x1f);
  get_systemtime(clock_id,start_ts);
  return;
}



/* ===== UNIT END 00441274_sleepms_until ===== */
/* ===== UNIT BEGIN 004412d8_bigendian_test BYTES=82 SHA256=aedaafc8beb76d0cdd6977f40e29c300bba79d7aeb6eea1f16fdc33a2ed19c9b ===== */
/* 004412d8 bigendian_test */

undefined4 bigendian_test(void)

{
  return 1;
}



/* ===== UNIT END 004412d8_bigendian_test ===== */
/* ===== UNIT BEGIN 004412fc_pthread_mutex_lock_debug BYTES=531 SHA256=85e0aca3c2f9c2878e9ed8feda4908a295c7eb8998a115941dd2ef53f6804c47 ===== */
/* 004412fc pthread_mutex_lock_debug */

#define k_clock_monotonic 1 /* CLOCK_MONOTONIC */

int pthread_mutex_lock_debug(pthread_mutex_t *mutex)

{
  int try_rc;
  int lock_rc;
  undefined1 start_ts [12];
  
  /* Trylock, falling back to a blocking lock; timing is measured for diagnostics. */
  get_systemtime(k_clock_monotonic,start_ts);
  try_rc = pthread_mutex_trylock(mutex);
  lock_rc = 0;
  if (try_rc != 0) {
    lock_rc = pthread_mutex_lock(mutex);
  }
  get_timediff_us(k_clock_monotonic,start_ts);
  return lock_rc;
}



/* ===== UNIT END 004412fc_pthread_mutex_lock_debug ===== */
/* ===== UNIT BEGIN 0044203c_get_popen_result BYTES=1385 SHA256=4e9e7e75309b94b265af9fe99966277d663ea1eccf2d46831b93524b5c3a2e1f ===== */
/* 0044203c get_popen_result */

#define k_popen_err 0xffffffff /* -1: popen/lock/fread failure */

size_t get_popen_result(char *cmd,void *out_buf,size_t buf_len,char wait_lock)

{
  int rc;
  FILE *pipe;
  size_t nread;
  char *err_text;
  
  /* Run cmd through popen under the fix_system mutex and read up to buf_len bytes. */
  if ((cmd == (char *)0x0) || (out_buf == (void *)0x0)) {
    err_text = "pointer is null";
  }
  else {
    if (0 < (int)buf_len) {
      if (g_fix_system_mutex_inited == '\0') {
        rc = pthread_mutex_init((pthread_mutex_t *)&g_fix_system_mutex,(pthread_mutexattr_t *)0x0);
        if (rc != 0) {
          return k_popen_err;
        }
        g_fix_system_mutex_inited = '\x01';
      }
      if (wait_lock == '\0') {
        rc = pthread_mutex_trylock((pthread_mutex_t *)&g_fix_system_mutex);
        if (rc != 0) {
          return k_popen_err;
        }
      }
      else {
        pthread_mutex_lock((pthread_mutex_t *)&g_fix_system_mutex);
      }
      pipe = popen(cmd,"r");
      if (pipe == (FILE *)0x0) {
        nread = k_popen_err;
        puts("popen ERROR");
      }
      else {
        nread = fread(out_buf,1,buf_len,pipe);
        pclose(pipe);
      }
      pthread_mutex_unlock((pthread_mutex_t *)&g_fix_system_mutex);
      return nread;
    }
    err_text = "lenght is null";
  }
  puts(err_text);
  return k_popen_err;
}



/* ===== UNIT END 0044203c_get_popen_result ===== */
/* ===== UNIT BEGIN 00442174_HOST_ENDIAN_FLOAT BYTES=248 SHA256=8a5ee7d084c53699c3d8a625c65a751369bc9e410ab051cfbe723db6c1521275 ===== */
/* 00442174 HOST_ENDIAN_FLOAT */

uint HOST_ENDIAN_FLOAT(uint value)

{
  /* Byte-swap a 32-bit float bit pattern between host and big-endian order. */
  return value << 0x18 | (value >> 8 & 0xff) << 0x10 | value >> 8 & 0xff00 | value >> 0x18;
}



/* ===== UNIT END 00442174_HOST_ENDIAN_FLOAT ===== */
/* ===== UNIT BEGIN 00442490_switch_to_country_code BYTES=1199 SHA256=92e91812767490e957bfae408c7ca2ea2626d129b994854328757a42d47a5ef3 ===== */
/* 00442490 switch_to_country_code */

#define k_cmd_buf_size 0x200 /* 512-byte shell command buffer */
#define k_country_code_mask 0xffff /* country code is a 16-bit value */

void switch_to_country_code(uint country_code)

{
  char cmd_buf [512];
  
  /* Capture begin time, run the country-switch insmod sequence, capture end time. */
  gettimeofday((timeval *)&g_wifi_country_code_begin_sec,(__timezone_ptr_t)0x0);
  memset(cmd_buf,0,k_cmd_buf_size);
  sprintf(cmd_buf,
          "%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;%s;insmod /lib/modules/3.10.49/ath.ko default_country=%d;%s;%s;%s;%s"
          ,"killall -q  wpa_supplicant","killall -q  udhcpc","ifconfig wlan0 down","rmmod ath9k",
          "rmmod ath9k_common","rmmod ath9k_hw","rmmod ath","rmmod mac80211","rmmod cfg80211",
          "insmod /lib/modules/3.10.49/cfg80211","insmod /lib/modules/3.10.49/mac80211",
          country_code & k_country_code_mask,"insmod /lib/modules/3.10.49/ath9k_hw.ko",
          "insmod /lib/modules/3.10.49/ath9k_common.ko","insmod /lib/modules/3.10.49/ath9k.ko",
          "ifconfig wlan0 up");
  fix_system(cmd_buf);
  gettimeofday((timeval *)&g_wifi_country_code_end_sec,(__timezone_ptr_t)0x0);
  return;
}



/* ===== UNIT END 00442490_switch_to_country_code ===== */
/* ===== UNIT BEGIN 004425a8_usb_loop_handler BYTES=1177 SHA256=6dffbc25579a19ef371cb80c37cb3c4e5280731ae5a3346c070999a53641512d ===== */
/* 004425a8 usb_loop_handler */

#define k_usb_pool_buf_size 0x40 /* popen output buffer for the TD pool count */
#define k_usb_pool_hi 0x22 /* TD pool high-water mark that triggers a reset */
#define k_usb_pool_lo 0x23 /* TD pool low-water mark that clears the state */

void usb_loop_handler(void)

{
  int popen_rc;
  uint pool_count;
  char out_buf [64];
  
  /* Reset USB host when the TD pool grows past the high mark; clear state below the low mark. */
  if (usb_state._0_1_ == '\0') {
    popen_rc = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                             ,out_buf,k_usb_pool_buf_size,0);
    if ((popen_rc != 0) && (pool_count = atoi(out_buf), k_usb_pool_hi < pool_count)) {
      com_usb_reset();
      usb_state._0_1_ = '\x01';
    }
  }
  else if (((usb_state._0_1_ == '\x01') &&
           (popen_rc = get_popen_result("grep ci13xxx_td /sys/devices/platform/ci_hdrc/pools | awk \'{print $2}\'"
                                     ,out_buf,k_usb_pool_buf_size,0), popen_rc != 0)) &&
          (pool_count = atoi(out_buf), pool_count < k_usb_pool_lo)) {
    usb_state._0_1_ = '\0';
  }
  return;
}



/* ===== UNIT END 004425a8_usb_loop_handler ===== */
/* ===== UNIT BEGIN 00442664_set_dec_to_file BYTES=555 SHA256=8f543bfb96d2ad588ea6fabcbec9fa4e2a2c172b4bf6e5a82e261de95346cfea ===== */
/* 00442664 set_dec_to_file */

#define k_dec_out_buf_size 0x40 /* popen output buffer size */
#define k_file_io_err (-1) /* -1: null path / failure */

int set_dec_to_file(char *path,int value)

{
  int popen_rc;
  char cmd_buf [512];
  undefined1 out_buf [68];
  
  if (path == (char *)0x0) {
    return k_file_io_err;
  }
  /* Write the value with echo/cat and return 0 on success. */
  sprintf(cmd_buf,"echo %d > %s && cat %s",value,path,path);
  popen_rc = get_popen_result(cmd_buf,out_buf,k_dec_out_buf_size,1);
  return -(uint)(popen_rc == 0);
}



/* ===== UNIT END 00442664_set_dec_to_file ===== */
/* ===== UNIT BEGIN 004426bc_get_dec_from_file BYTES=655 SHA256=079569047ccf7f58677a58c343642c4593484e72d5af7d519ba564e5d8dd23d4 ===== */
/* 004426bc get_dec_from_file */

#define k_file_io_err 0xffffffff /* -1: null path / popen failure */
#define k_dec_out_buf_size 0x40 /* popen output buffer size */

undefined4 get_dec_from_file(char *path,int_u *out_value)

{
  int popen_rc;
  undefined4 rc;
  char cmd_buf [512];
  char out_buf [64];
  
  if (path == (char *)0x0) {
    return k_file_io_err;
  }
  /* Read an integer back through cat and atoi. */
  sprintf(cmd_buf,"cat %s",path);
  popen_rc = get_popen_result(cmd_buf,out_buf,k_dec_out_buf_size,1);
  rc = k_file_io_err;
  if (popen_rc != 0) {
    popen_rc = atoi(out_buf);
    *out_value = popen_rc;
    rc = 0;
  }
  return rc;
}



/* ===== UNIT END 004426bc_get_dec_from_file ===== */
/* ===== UNIT BEGIN 00442728_read_dev_urandom BYTES=363 SHA256=4826a18b17e3bba40fb9d5ae1e86599c0ba30a8f028e02d4f1536c64fdd42c48 ===== */
/* 00442728 read_dev_urandom */

int read_dev_urandom(void *buf,size_t len)

{
  int fd;
  ssize_t nread;
  int rc;
  
  /* Fill buf from /dev/urandom; return 0 on success. */
  if ((buf == (void *)0x0) || (fd = open("/dev/urandom",0), fd < 0)) {
    rc = -1;
  }
  else {
    nread = read(fd,buf,len);
    rc = nread >> 0x1f;
    close(fd);
  }
  return rc;
}



/* ===== UNIT END 00442728_read_dev_urandom ===== */
/* ===== UNIT BEGIN 004434d0_serial_open BYTES=186 SHA256=7a693d646b2d65f780ea1c22b6c04a4d8062e74579d08705ba7436d9b43a5310 ===== */
/* 004434d0 serial_open */

#define k_serial_open_flags 0x882 /* O_RDWR|O_NOCTTY|O_NONBLOCK */

void serial_open(char *dev_path)

{
  open(dev_path,k_serial_open_flags,0);
  return;
}



/* ===== UNIT END 004434d0_serial_open ===== */
/* ===== UNIT BEGIN 004434dc_serial_close BYTES=113 SHA256=98ea51140989625e1afafb3e7a18b484357047fcac19e60150a908412e70600a ===== */
/* 004434dc serial_close */

int serial_close(int fd)

{
  int rc;
  
  rc = close(fd);
  return rc >> 0x1f;
}



/* ===== UNIT END 004434dc_serial_close ===== */
/* ===== UNIT BEGIN 004434fc_serial_setup BYTES=3226 SHA256=112f5b377548adf9958b09bd378c128ecb11b934f3161f8ce36d7d3344ce2d8b ===== */
/* 004434fc serial_setup */

#define k_baud_table_entries 0x10 /* entries in the baud const/rate tables */
#define k_tcsetattr_action 0x540e /* tcsetattr action: flush and set */
#define k_cflag_cs8_local 0x880 /* CS8|CREAD|CLOCAL */
#define k_serial_data_bits_7 7 /* 7 data bits */
#define k_serial_data_bits_8 8 /* 8 data bits */

int serial_setup(int fd,int baud_const,int data_bits,char parity,int stop_bits)

{
  int work;
  int next_idx;
  speed_t baud_speed;
  unsigned char __pad16[16]; unsigned char __frame[21662];
#define baud_const_tab (*( int (*)[16] )( __frame + 0 ))
#define baud_value_tab (*( speed_t (*)[16] )( __frame + 64 ))
#define tio_iflag (*( uint * )( __frame + 128 ))
#define tio_oflag (*( uint * )( __frame + 132 ))
#define tio_cflag (*( uint * )( __frame + 136 ))
#define tio_lflag (*( uint * )( __frame + 140 ))
#define tio_cc4 (*( cc_t * )( __frame + 149 ))
#define tio_cc5 (*( cc_t * )( __frame + 150 ))

  /* Translate (baud constant, data bits, parity, stop bits) into termios flags. */
  memcpy(baud_value_tab,&k_termios_baud_const_table,0x40);
  memcpy(baud_const_tab,&k_termios_baud_rate_table,0x40);
  work = tcgetattr(fd,(termios *)&tio_iflag);
  if (work < 0) {
    perror("Unable to get the attribute");
  }
  else {
    tio_cflag = tio_cflag & 0xffffffcf | k_cflag_cs8_local;
    work = 0;
    do {
      next_idx = work + 1;
      if (baud_const == baud_const_tab[work]) {
        baud_speed = baud_value_tab[work];
        cfsetispeed((termios *)&tio_iflag,baud_speed);
        cfsetospeed((termios *)&tio_iflag,baud_speed);
        if (data_bits == k_serial_data_bits_7) {
          tio_cflag = tio_cflag | 0x20;
        }
        else {
          if (data_bits != k_serial_data_bits_8) {
            return -1;
          }
          tio_cflag = tio_cflag | 0x30;
        }
        if (parity == 'O') {
LAB_0044368c:
          tio_iflag = tio_iflag | 0x30;
          tio_cflag = tio_cflag | 0x300;
          goto LAB_004436c8;
        }
        if (parity < 'P') {
          if (parity == 'E') {
LAB_004436a8:
            tio_iflag = tio_iflag | 0x30;
            tio_cflag = tio_cflag & 0xfffffdff | 0x100;
            goto LAB_004436c8;
          }
          if (parity != 'N') {
            return -1;
          }
        }
        else if (parity != 'n') {
          if (parity == 'o') goto LAB_0044368c;
          if (parity != 'e') {
            return -1;
          }
          goto LAB_004436a8;
        }
        tio_iflag = tio_iflag & 0xffffffef;
        tio_cflag = tio_cflag & 0xfffffeff;
LAB_004436c8:
        if (stop_bits == 1) {
          tio_cflag = tio_cflag & 0xffffffbf;
        }
        else {
          if (stop_bits != 2) {
            return -1;
          }
          tio_cflag = tio_cflag | 0x40;
        }
        tio_lflag = tio_lflag & 0xffffffe4;
        tio_oflag = tio_oflag & 0xfffffffe;
        tio_cflag = tio_cflag & 0x7fffffff;
        tio_iflag = tio_iflag & 0xffffe23f;
        tcflush(fd,0);
        tio_cc5 = '\x01';
        tio_cc4 = '\0';
        work = tcsetattr(fd,k_tcsetattr_action,(termios *)&tio_iflag);
        return work >> 0x1f;
      }
      work = next_idx;
    } while (next_idx != k_baud_table_entries);
  }
  return -1;
}



/* ===== UNIT END 004434fc_serial_setup ===== */
/* ===== UNIT BEGIN 00444334_FUN_00444334 BYTES=643 SHA256=021818878532ac55d1ca9a3ebb191365c1cb7aa18cc94f7371e5370756cecf46 ===== */
/* 00444334 FUN_00444334 (added from Ghidra) */

bool FUN_00444334(void)

{
  bool is_exact;
  short fixed_int;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_int = __fixdfsi();
  as_double = __floatsidf((int)fixed_int);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_int = __fixdfsi();
    as_double = __floatsidf((int)fixed_int);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}



/* ===== UNIT END 00444334_FUN_00444334 ===== */
/* ===== UNIT BEGIN 0044437c_FUN_0044437c BYTES=638 SHA256=c526b5bc796f110ebc5b71fd197c8becd1a5a2ba633d51d94b365f6ddde51a8c ===== */
/* 0044437c FUN_0044437c (added from Ghidra) */

bool FUN_0044437c(void)

{
  bool is_exact;
  undefined4 fixed_int;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_int = __fixdfsi();
  as_double = __floatsidf(fixed_int);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_int = __fixdfsi();
    as_double = __floatsidf(fixed_int);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}



/* ===== UNIT END 0044437c_FUN_0044437c ===== */
/* ===== UNIT BEGIN 004443bc_FUN_004443bc BYTES=696 SHA256=b602224e0c4c23bc385fc0307b463151e2df5dc5ddf793db0bd7d8481bf31d77 ===== */
/* 004443bc FUN_004443bc (added from Ghidra) */

bool FUN_004443bc(void)

{
  bool is_exact;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  as_double = __fixdfdi();
  as_double = __floatdidf((int)((ulonglong)as_double >> 0x20),(int)as_double);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    as_double = __fixdfdi();
    as_double = __floatdidf((int)((ulonglong)as_double >> 0x20),(int)as_double);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}



/* ===== UNIT END 004443bc_FUN_004443bc ===== */
/* ===== UNIT BEGIN 0044440c_FUN_0044440c BYTES=649 SHA256=bb0e7f9f5bc14c94f6e28c9c9e0d42d1c229ce63ec0e22195fcc4b5cb675aa55 ===== */
/* 0044440c FUN_0044440c (added from Ghidra) */

bool FUN_0044440c(void)

{
  bool is_exact;
  undefined1 fixed_uint;
  int cmp_rc;
  undefined8 as_double;
  
  /* Check that double -> integer -> double round-trips exactly (soft-float helpers). */
  fixed_uint = __fixunsdfsi();
  as_double = __floatsidf(fixed_uint);
  cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
  if (cmp_rc == 0) {
    fixed_uint = __fixunsdfsi();
    as_double = __floatsidf(fixed_uint);
    cmp_rc = __eqdf2((int)((ulonglong)as_double >> 0x20),(int)as_double);
    is_exact = cmp_rc == 0;
  }
  else {
    is_exact = false;
  }
  return is_exact;
}



/* ===== UNIT END 0044440c_FUN_0044440c ===== */
/* ===== UNIT BEGIN 004446e0_add_test_table_info BYTES=711 SHA256=f8ae1232b720b1b4d38bf31d867f654087ba7ae45b2ab42474463c3d8f9ebc0e ===== */
extern void dbgv(const char*,unsigned); extern int rm_quiet;
/* 004446e0 add_test_table_info */

#define k_autotest_max_tests 0x1e /* test table capacity */

bool add_test_table_info(undefined4 test_entry)

{
  bool added;
  undefined4 *p_slot;
  
  if (!rm_quiet) dbgv("ati_p1",(unsigned)(uintptr_t)test_entry);
  /* Append a test-table entry while capacity remains. */
  added = g_autotest_test_cnt < k_autotest_max_tests;
  if (added) {
    p_slot = &g_autotest_test_tab + g_autotest_test_cnt;
    g_autotest_test_cnt = g_autotest_test_cnt + 1;
    *p_slot = test_entry; if (!rm_quiet) dbgv("ati_idx",g_autotest_test_cnt); if (!rm_quiet) dbgv("ati_slot",(unsigned)(uintptr_t)p_slot);
  }
  return added;
}



/* ===== UNIT END 004446e0_add_test_table_info ===== */
/* ===== UNIT BEGIN 00445bc8_set_module_obse_send_frequency BYTES=1801 SHA256=13ca7dd7cb4ee3974f4191df4214a0b7714bbcde2840317b7d1922207ff0aa33 ===== */
/* 00445bc8 set_module_obse_send_frequency */

#define k_autotest_err_mode_off 7 /* error: auto-test mode is off */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_max_send_freq 0x32 /* cap the per-module send frequency */
#define k_autotest_freq_stride 0x10 /* per-module frequency table stride */
#define k_proto_cmd_autotest_set_freq 0xee /* protocol cmd: set observable frequency */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void set_module_obse_send_frequency(undefined4 proto_ctx,int request)

{
  uint module_idx;
  byte freq;
  undefined1 cfg_hdr [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define reply_byte (*( undefined1 (*)[12] )( __frame + 0 ))
  /* Clamp and store the per-module observable send frequency, or return an error code. */
  reply_byte[0] = 0;
  if (g_autotest_mode == 0) {
    reply_byte[0] = k_autotest_err_mode_off;
  }
  else {
    module_idx = (uint)*(ushort *)(request + 0xf);
    if (module_idx < k_autotest_module_count) {
      if ((&g_autotest_module_obs_cnt_tab)[module_idx * 8] == 0) {
        reply_byte[0] = 9;
      }
      else {
        freq = *(byte *)(request + 0x11);
        if (k_autotest_max_send_freq < freq) {
          freq = k_autotest_max_send_freq;
        }
        (&g_autotest_module_obs_freq_tab)[module_idx * k_autotest_freq_stride] = freq;
      }
    }
    else {
      reply_byte[0] = 1;
    }
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_set_freq,reply_byte,1);
  return;
}



/* ===== UNIT END 00445bc8_set_module_obse_send_frequency ===== */
/* ===== UNIT BEGIN 00445c8c_set_case_data BYTES=8327 SHA256=fbaf1a33ea3531fc562803de2639635f1b58f9a4720b906b2927202369b807e9 ===== */
/* 00445c8c set_case_data */

#define k_autotest_err_mode_off 7 /* error: auto-test mode is off */
#define k_autotest_err_bad_module 1 /* error: invalid module index */
#define k_autotest_err_bad_index 2 /* error: invalid case item index */
#define k_autotest_err_bad_length 4 /* error: payload shorter than the item range */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_module_mask_off 0xc /* module info field: observable bitmask */
#define k_autotest_module_case_cnt_off 0x14 /* module info field: case count */
#define k_autotest_module_case_tab_off 4 /* module info field: case table pointer */
#define k_autotest_case_stride 0x30 /* case entry stride */
#define k_autotest_item_type_off 0xc /* case entry field: value type id */
#define k_autotest_item_cb_off 0x28 /* case entry field: data formatter callback */
#define k_autotest_type_string 10 /* string value type id */
#define k_autotest_type_none 0xff /* type 0xff: no value */
#define k_autotest_req_module_off 0xf /* request field: module index */
#define k_autotest_req_item_off 0x11 /* request field: case item index */
#define k_autotest_req_data_off 0x13 /* request field: case data */
#define k_autotest_case_req_hdr_len 4 /* module+item ids before the case data */
#define k_autotest_case_payload_hdr_len 5 /* status + module/item ids */
#define k_autotest_case_data_max 0x127 /* max formatted case data bytes */
#define k_autotest_case_payload_max 300 /* max case reply payload bytes */
#define k_autotest_status_shift 0x18 /* status byte packed at the MSB */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_proto_cmd_autotest_case_data 0xf0 /* protocol cmd: case data */

void set_case_data(undefined4 proto_ctx,int request)

{
  bool len_underflow;
  int_u *p_case_item;
  int work_i;
  uint type_or_len;
  ushort reply_len;
  uint end_idx;
  uint item_idx;
  int p_case_list;
  byte *p_in;
  uint remaining;
  byte *p_payload;
  unsigned char __pad16[16]; unsigned char __frame[688];
#define reply_hdr (*( undefined4 * )( __frame + 0 ))
#define reply_hdr_b4 (*( undefined1 * )( __frame + 4 ))
#define cb_arg (*( undefined4 * )( __frame + 332 ))
#define data_len (*( ushort * )( __frame + 336 ))
#define status_buf (*( byte (*)[6] )( __frame + 338 ))

  undefined1 data_buf [295];
  undefined1 cfg_hdr [24];
  undefined1 *p_data_buf;
  ushort *p_data_len;

  byte *p_str_src;
  
  p_payload = (byte *)(request + k_autotest_req_data_off);
  if (g_autotest_mode == 0) {
    status_buf[0] = k_autotest_err_mode_off;
  }
  else {
    if (*(ushort *)(request + k_autotest_req_module_off) < k_autotest_module_count) {
      work_i = (&g_autotest_module_info_tab)[(uint)*(ushort *)(request + k_autotest_req_module_off) * k_autotest_module_info_stride];
      p_case_list = *(int_u *)(work_i + k_autotest_module_case_tab_off);
      end_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
      if ((end_idx < *(ushort *)(work_i + k_autotest_module_case_cnt_off)) &&
         (((int)(uint)*(byte *)(*(int_u *)(work_i + k_autotest_module_mask_off) + (uint)(*(ushort *)(request + k_autotest_req_item_off) >> 3)) >>
           (end_idx & 7) & 1U) != 0)) {
        /* Request payload length is a 12-bit field minus the 4-byte id header. */
        remaining = ((uint)*(byte *)(request + 2) | (*(byte *)(request + 1) & 0xf) << 8) - k_autotest_case_req_hdr_len & k_autotest_u16_mask;
        item_idx = end_idx;
        p_in = p_payload;
        do {
          type_or_len = (uint)*(byte *)(p_case_list + item_idx * k_autotest_case_stride + k_autotest_item_type_off);
          if (((end_idx < item_idx) &&
              (((int)(uint)*(byte *)(*(int_u *)(work_i + k_autotest_module_mask_off) + (item_idx >> 3)) >> (item_idx & 7) & 1U) != 0
              )) || (type_or_len == k_autotest_type_none)) break;
          if (type_or_len == k_autotest_type_string) {
            type_or_len = *p_in + 1;
            if (remaining < type_or_len) goto LAB_00445e6c;
            remaining = (remaining - 1) - (uint)*p_in;
          }
          else if (type_or_len < k_autotest_type_string) {
            type_or_len = (uint)*(byte *)((int)&k_autotest_observable_type_len_table + type_or_len);
            len_underflow = remaining < type_or_len;
            remaining = remaining - type_or_len;
            if (len_underflow) goto LAB_00445e6c;
          }
          else {
            type_or_len = 0;
          }
          item_idx = item_idx + 1 & k_autotest_u16_mask;
          p_in = p_in + type_or_len;
          remaining = remaining & k_autotest_u16_mask;
        } while (item_idx < *(ushort *)(work_i + k_autotest_module_case_cnt_off));
        if (remaining == 0) {
          end_idx = item_idx - 1 & k_autotest_u16_mask;
          status_buf[0] = 0;
        }
        else {
LAB_00445e6c:
          end_idx = 0;
          status_buf[0] = k_autotest_err_bad_length;
        }
      }
      else {
        status_buf[0] = k_autotest_err_bad_index;
        end_idx = 0;
      }
      goto LAB_00445e74;
    }
    status_buf[0] = k_autotest_err_bad_module;
  }
  end_idx = 0;
  p_case_list = 0;
LAB_00445e74:
  if (status_buf[0] == 0) {
    item_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
    p_case_item = (int_u *)(p_case_list + item_idx * k_autotest_case_stride);
    p_in = p_payload;
    if ((*p_case_item != 0) || (p_case_item[2] == 0)) {
      for (; item_idx <= end_idx; item_idx = item_idx + 1 & k_autotest_u16_mask) {
        p_case_item = (int_u *)(p_case_list + item_idx * k_autotest_case_stride);
        if (*(char *)(p_case_item + 3) == k_autotest_type_string) {
          remaining = (uint)*p_in;
          p_str_src = p_in + 1;
          memcpy((void *)*p_case_item,p_in + 1,remaining);
          *(undefined1 *)(*p_case_item + remaining) = 0;
          p_in = p_str_src + remaining;
        }
        else {
          work_i = autotest_value_copy((void *)*p_case_item,p_in);
          p_in = p_in + work_i;
        }
      }
    }
    p_case_list = p_case_list + (uint)*(ushort *)(request + k_autotest_req_item_off) * k_autotest_case_stride;
    if (*(int_u *)(p_case_list + k_autotest_item_cb_off) == 0) {
      reply_hdr_b4 = 0;
      reply_hdr = (uint)status_buf[0] << k_autotest_status_shift;
      memcpy((void *)((int)&reply_hdr + 1),(void *)(request + k_autotest_req_module_off),4);
      protocol_sendcfg_receiver
                (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
                 *(byte *)(request + 9) & k_autotest_flag_mask);
      p_payload = (byte *)&reply_hdr;
      reply_len = k_autotest_case_payload_hdr_len;
    }
    else {
      cb_arg = 0;
      memset(&reply_hdr,0,k_autotest_case_payload_max);
      data_len = 0;
      reply_hdr = CONCAT13(status_buf[0],reply_hdr._1_3_);
      memcpy((void *)((int)&reply_hdr + 1),(void *)(request + k_autotest_req_module_off),4);
      /* cb_arg reports the formatter output capacity (0x127 bytes). */
      cb_arg = CONCAT22(k_autotest_case_data_max,cb_arg._2_2_);
      p_data_buf = data_buf;
      p_data_len = &data_len;
      (**(code **)(p_case_list + k_autotest_item_cb_off))(p_payload,p_data_buf,p_data_len,cb_arg);
      /* end_idx reuse: temporarily holds the clamped reply length. */
      end_idx = data_len + k_autotest_case_payload_hdr_len;
      if (k_autotest_case_payload_max < end_idx) {
        end_idx = k_autotest_case_payload_max;
      }
      data_len = (ushort)end_idx;
      protocol_sendcfg_receiver
                (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
                 *(byte *)(request + 9) & k_autotest_flag_mask);
      p_payload = (byte *)&reply_hdr;
      reply_len = data_len;
    }
  }
  else {
    protocol_sendcfg_receiver
              (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
               *(byte *)(request + 9) & k_autotest_flag_mask);
    p_payload = status_buf;
    reply_len = 1;
  }
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_case_data,p_payload,reply_len);
  return;
}



/* ===== UNIT END 00445c8c_set_case_data ===== */
/* ===== UNIT BEGIN 004460d0_FUN_004460d0 BYTES=539 SHA256=f50bb0f868c5eca6688be1b827b5916c63d7df1c7bb502c1ab4214f069b347eb ===== */
/* 004460d0 __do_global_ctors_aux (was FUN_004460d0) */

#define k_ctor_terminator 0xffffffff /* -1 terminates the .ctors list */
void __do_global_ctors_aux(void) __asm__("FUN_004460d0");
void __do_global_ctors_aux(void)

{
  undefined4 *p_ctor;
  code *ctor;
  
  /* Run constructors backwards through the .ctors terminator. */
  p_ctor = &g_runtime_ctors_terminator;
  ctor = g_runtime_ctors_terminator;
  while (ctor != (code *)k_ctor_terminator) {
    p_ctor = p_ctor + -1;
    (*ctor)();
    ctor = (code *)*p_ctor;
  }
  return;
}



/* ===== UNIT END 004460d0_FUN_004460d0 ===== */
