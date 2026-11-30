/* 0042f0e8 atsha204a_watchdog */

int atsha204a_watchdog(void)

{
  char challenge_byte;
  int byte_idx;
  char *p_challenge_byte;
  int status;
  unsigned char __pad16[16]; unsigned char __frame[384];
#define checkmac_packet (*( undefined1 (*)[2] )( __frame + 0 ))
#define checkmac_key_id (*( undefined2 * )( __frame + 2 ))
#define checkmac_field8 (*( undefined4 * )( __frame + 8 ))
#define checkmac_field20 (*( undefined4 * )( __frame + 20 ))
#define checkmac_field28 (*( undefined4 * )( __frame + 28 ))
#define nonce_word0 (*( undefined4 * )( __frame + 168 ))
#define nonce_word1 (*( undefined4 * )( __frame + 172 ))
#define nonce_word2 (*( undefined4 * )( __frame + 176 ))
#define nonce_word3 (*( undefined4 * )( __frame + 180 ))
#define nonce_word4 (*( undefined4 * )( __frame + 184 ))
#define nonce_tail (*( undefined1 (*)[4] )( __frame + 188 ))
#define challenge_buf (*( char (*)[16] )( __frame + 204 ))

  undefined1 *p_serial;

  undefined1 *p_mac;
  char *p_challenge;

  undefined *p_data_key;

  undefined1 *p_nonce_out;
  undefined1 nonce_out_buf [36];
  undefined1 tmp_buf [32];
  undefined1 mac_buf [32];
  undefined1 nonce_seed_buf [32];

  undefined4 *p_nonce_words;
  undefined1 *p_tmp_buf;
  undefined1 *p_nonce_out2;

  undefined1 serial_buf [12];
  
  /* CryptoAuthLib CheckMac self-test: feed the chip serial, a random nonce and
     a challenge through atcah_check_mac/atcab_checkmac to verify the MAC path. */
  oled_disable();
  status = 0xf8;
  byte_idx = atsha204a_data_zone_is_locked();
  if (byte_idx != 0) {
    memset(nonce_seed_buf,0x55,0x20);
    status = atcab_mac(0,0,nonce_seed_buf,mac_buf);
    if (status == 0) {
      challenge_buf[0] = '\b';
      challenge_buf[1] = '\0';
      challenge_buf[2] = '\0';
      challenge_buf[3] = '\0';
      challenge_buf[4] = '\0';
      challenge_buf[5] = '\0';
      challenge_buf[6] = '\0';
      challenge_buf[7] = '\0';
      challenge_buf[8] = '\0';
      challenge_buf[9] = '\0';
      challenge_buf[10] = '\0';
      challenge_buf[0xb] = '\0';
      challenge_buf[0xc] = 0;
      status = atcab_checkmac(0,0,nonce_seed_buf,mac_buf,challenge_buf);
      if (status == 0) {
        status = atcab_read_serial_number(serial_buf);
        if (status == 0) {
          memset(nonce_out_buf,0,0x24);
          p_nonce_words = &nonce_word0;
          nonce_word0 = 0;
          p_tmp_buf = tmp_buf;
          p_nonce_out2 = nonce_out_buf;
          nonce_word1 = 0;
          nonce_word2 = 0;
          nonce_word3 = 0;
          nonce_word4 = 0;
          nonce_tail[0] = 0;
          status = atcab_nonce_rand();
          if ((status == 0) && (status = atcah_nonce(nonce_tail), status == 0)) {
            byte_idx = 0;
            do {
              p_challenge_byte = challenge_buf + byte_idx;
              challenge_byte = (char)byte_idx;
              byte_idx = byte_idx + 1;
              *p_challenge_byte = challenge_byte + -0x10;
            } while (byte_idx != 0xd);
            checkmac_packet[0] = 1;
            p_challenge = challenge_buf;
            p_nonce_out = nonce_out_buf;
            checkmac_key_id = 0;
            checkmac_field8 = 0;
            checkmac_field20 = 0;
            p_data_key = &k_atsha_data_key_zone0;
            checkmac_field28 = 0;
            p_serial = serial_buf;
            p_mac = mac_buf;
            status = atcah_check_mac(checkmac_packet);
            if ((status == 0) &&
               (status = atcab_checkmac(checkmac_packet[0],checkmac_key_id,checkmac_field8,p_mac,p_challenge), status == 0)
               ) {
              status = atcab_release();
            }
          }
        }
      }
    }
  }
  oled_enable();
  return -(uint)(status != 0);
}


