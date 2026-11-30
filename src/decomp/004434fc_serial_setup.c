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


