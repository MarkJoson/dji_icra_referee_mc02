/* Cluster: atcah_atsha
 * STORAGE CONTAINER ONLY - never compiled as a translation unit.
 * Build extracts each UNIT block to build/unit_src/<unit>.c.
 * See src/merge_units.tsv and docs/CLUSTERS.md.
 */
/* ===== UNIT BEGIN 0042e990_FUN_0042e990 BYTES=494 SHA256=59d8552e2cbc2571f049aea226eadb6fb5dd5170ee0969804eca6bd7c08ab177 ===== */
/* 0042e990 atsha204a_data_zone_is_locked (was FUN_0042e990) */
undefined1 atsha204a_data_zone_is_locked(void) __asm__("FUN_0042e990");
undefined1 atsha204a_data_zone_is_locked(void)

{
  int lock_ret;
  undefined1 locked;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define zone_state (*( undefined1 (*)[12] )( __frame + 0 ))
  zone_state[0] = 0;
  lock_ret = atcab_is_locked(1,zone_state);
  locked = 0;
  if (lock_ret == 0) {
    locked = zone_state[0];
  }
  return locked;
}



/* ===== UNIT END 0042e990_FUN_0042e990 ===== */
/* ===== UNIT BEGIN 0042e9c4_FUN_0042e9c4 BYTES=500 SHA256=b2b2cf8310114f1b648140d1ecb20e99bf59f0299695aad2c8e0affdfaed6ac9 ===== */
/* 0042e9c4 atsha204a_read_enc_data (was FUN_0042e9c4) */
int atsha204a_read_enc_data(undefined4 slot_idx,undefined4 data_out,undefined4 block,undefined4 key) __asm__("FUN_0042e9c4");
int atsha204a_read_enc_data(undefined4 slot_idx,undefined4 data_out,undefined4 block,undefined4 key)

{
  int ret;
  
  ret = atsha204a_data_zone_is_locked();
  if (ret == 0) {
    ret = -1;
  }
  else {
    ret = atcab_read_encrypted(slot_idx,data_out,block,key);
    ret = -(uint)(ret != 0);
  }
  return ret;
}



/* ===== UNIT END 0042e9c4_FUN_0042e9c4 ===== */
/* ===== UNIT BEGIN 0042ea24_atsha204a_lock_config_zone BYTES=515 SHA256=56b4630bf57345288113eb2329bc5f43c9318e5c4241d4ff7a9cd3acb1f66183 ===== */
/* 0042ea24 atsha204a_lock_config_zone */

int atsha204a_lock_config_zone(void)

{
  int status;
  int lock_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define lock_status_resp (*( char (*)[12] )( __frame + 0 ))
  lock_status_resp[0] = '\0';
  status = atcab_is_locked(0,lock_status_resp);
  lock_result = 2;
  if ((status == 0) && (lock_result = 1, lock_status_resp[0] == '\0')) {
    status = atcab_lock_config_zone();
    lock_result = (uint)(status != 0) << 1;
  }
  return lock_result;
}



/* ===== UNIT END 0042ea24_atsha204a_lock_config_zone ===== */
/* ===== UNIT BEGIN 0042ea74_atsha204a_lock_data_zone BYTES=727 SHA256=5ce856e3427f79aaef86f9eba1d705fae52a1410358fd9baf9635a8f465ce8e5 ===== */
/* 0042ea74 atsha204a_lock_data_zone */

byte atsha204a_lock_data_zone(void)

{
  int status;
  byte lock_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char * )( __frame + 0 ))
#define config_lock_resp (*( char (*)[11] )( __frame + 1 ))

  config_lock_resp[0] = '\0';
  data_lock_resp = '\0';
  status = atcab_is_locked(0,config_lock_resp);
  if ((status == 0) && (status = atcab_is_locked(1,&data_lock_resp), status == 0)) {
    lock_result = 1;
    if ((config_lock_resp[0] != '\0') && (lock_result = 2, data_lock_resp == '\0')) {
      status = atcab_lock_data_zone();
      lock_result = -(status != 0) & 3;
    }
  }
  else {
    lock_result = 3;
  }
  return lock_result;
}



/* ===== UNIT END 0042ea74_atsha204a_lock_data_zone ===== */
/* ===== UNIT BEGIN 0042eaf4_atsha204a_write_slot BYTES=784 SHA256=b3605dbfd26e8ab906415f4887130cd9c9b5a1542040a2c6c19cdd065547f401 ===== */
/* 0042eaf4 atsha204a_write_slot */

byte atsha204a_write_slot(undefined2 slot_id,undefined4 slot_data)

{
  int status;
  byte write_result;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char * )( __frame + 0 ))
#define config_lock_resp (*( char (*)[11] )( __frame + 1 ))

  config_lock_resp[0] = '\0';
  data_lock_resp = '\0';
  status = atcab_is_locked(0,config_lock_resp);
  if ((status == 0) && (status = atcab_is_locked(1,&data_lock_resp), status == 0)) {
    write_result = 1;
    if ((config_lock_resp[0] != '\0') && (write_result = 2, data_lock_resp == '\0')) {
      status = atcab_write_zone(2,slot_id,0,0,slot_data,0x20);
      write_result = -(status != 0) & 3;
    }
  }
  else {
    write_result = 3;
  }
  return write_result;
}



/* ===== UNIT END 0042eaf4_atsha204a_write_slot ===== */
/* ===== UNIT BEGIN 0042eba0_atsha204a_read_slot BYTES=432 SHA256=9c1e0ed04a3f04d30bebaf97fcf250e0b8a50a7de5e183b42e9585549b2f9db4 ===== */
/* 0042eba0 atsha204a_read_slot */

void atsha204a_read_slot(undefined2 slot_id,undefined4 data_ptr)

{
  int status;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define data_lock_resp (*( char (*)[12] )( __frame + 0 ))
  data_lock_resp[0] = '\0';
  status = atcab_is_locked(1,data_lock_resp);
  if ((status == 0) && (data_lock_resp[0] != '\0')) {
    atcab_read_bytes_zone(2,slot_id,0,data_ptr,0x20);
  }
  return;
}



/* ===== UNIT END 0042eba0_atsha204a_read_slot ===== */
/* ===== UNIT BEGIN 0042ec0c_atsha204a_get_config_zone_handle BYTES=727 SHA256=d614eb7d6fdabb30f1b58f43da10f11c764adaa37a366a882da9a1f31ced9be3 ===== */
/* 0042ec0c atsha204a_get_config_zone_handle */

void atsha204a_get_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  int read_status;
  undefined1 config_read_buf [20];
  undefined1 config_payload_buf [68];
  undefined1 sendcfg_buf [28];
  
  oled_disable();
  read_status = atcab_read_config_zone(config_read_buf);
  oled_enable();
  printf("cmd %x: get_config zone. status:%d\r\n",0x1408,-(uint)(read_status != 0));
  if (-(uint)(read_status != 0) == 0) {
    protocol_sendcfg_receiver
              (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
               *(byte *)(req_payload + 9) & 0x1f);
    protocol_send_v0(sendcfg_buf,0x1408,config_payload_buf,0x20);
  }
  return;
}



/* ===== UNIT END 0042ec0c_atsha204a_get_config_zone_handle ===== */
/* ===== UNIT BEGIN 0042ec90_atsha204a_set_config_zone_handle BYTES=1029 SHA256=0d5c94a4e8c0bc10eb13af0a3d15a43e2203daa91733125d0570bf259e6f1f62 ===== */
/* 0042ec90 atsha204a_set_config_zone_handle */

void atsha204a_set_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  int status;
  char write_result;
  unsigned char __pad16[16]; unsigned char __frame[40];
#define lock_status_resp (*( char (*)[24] )( __frame + 0 ))
#define result_buf (*( char (*)[8] )( __frame + 24 ))

  result_buf[0] = '\x02';
  memcpy(&g_atsha_config_zone_data,(void *)(req_payload + 0xf),0x20);
  oled_disable();
  lock_status_resp[0] = '\0';
  status = atcab_is_locked(0,lock_status_resp);
  write_result = '\x02';
  if ((status == 0) && (write_result = '\x01', lock_status_resp[0] == '\0')) {
    status = atcab_write_config_zone(&g_atsha_config_zone_buf);
    write_result = (status != 0) << 1;
  }
  result_buf[0] = write_result;
  oled_enable();
  protocol_sendcfg_receiver
            (lock_status_resp,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(lock_status_resp,0x1409,result_buf,1);
  return;
}



/* ===== UNIT END 0042ec90_atsha204a_set_config_zone_handle ===== */
/* ===== UNIT BEGIN 0042ed44_atsha204a_get_data_zone_handle BYTES=2429 SHA256=fbdf8940374ef09005a6bfb0408b3d730e9c52b882589ddf4885ff12d18d526b ===== */
/* 0042ed44 atsha204a_get_data_zone_handle */

/* ATSHA204a data zone geometry: 16 slots of 32 bytes = 256-byte zone. */
#define k_atsha_data_slot_size 0x20
#define k_atsha_data_zone_size 0x100

void atsha204a_get_data_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  char zone_sel_tmp;
  undefined *p_zone_data;
  int slot_next;
  int next_slot;
  int slot_idx;
  unsigned char __pad16[16]; unsigned char __frame[5146];
#define zone_sel (*( char * )( __frame + 0 ))
  undefined1 zone_data_buf [259];
  undefined1 sendcfg_buf [32];
  
  /* Request byte 0xf selects the data zone: 0 => zone 0 (slots 0-7),
     1 => zone 1 (slots 8-15). */
  zone_sel_tmp = *(char *)(req_payload + 0xf);
  zone_sel = zone_sel_tmp;
  oled_disable();
  if (zone_sel_tmp == '\0') {
    slot_idx = 0;
    do {
      slot_next = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_idx * k_atsha_data_slot_size,0,&k_atsha_data_key_zone0);
      slot_idx = slot_next;
    } while (slot_next != 4);
    slot_next = 0x80;
    slot_idx = 4;
    do {
      next_slot = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_next,4,&k_atsha_data_key_zone1);
      slot_next = next_slot * k_atsha_data_slot_size;
      slot_idx = next_slot;
    } while (next_slot != 8);
  }
  else if (zone_sel_tmp == '\x01') {
    slot_idx = 8;
    do {
      slot_next = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_idx * k_atsha_data_slot_size,8,&k_atsha_data_key_zone2);
      slot_idx = slot_next;
    } while (slot_next != 0xc);
    slot_next = 0x180;
    slot_idx = 0xc;
    do {
      next_slot = slot_idx + 1;
      atsha204a_read_enc_data(slot_idx,&g_atsha204a_data_zone0_buf + slot_next,0xc,&k_atsha_data_key_zone3);
      slot_next = next_slot * k_atsha_data_slot_size;
      slot_idx = next_slot;
    } while (next_slot != 0x10);
  }
  oled_enable();
  if (zone_sel == '\0') {
    p_zone_data = &g_atsha204a_data_zone0_buf;
  }
  else {
    if (zone_sel != '\x01') goto LAB_0042eea8;
    p_zone_data = &g_atsha204a_data_zone1_buf;
  }
  memcpy(zone_data_buf,p_zone_data,k_atsha_data_zone_size);
LAB_0042eea8:
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140a,&zone_sel,0x101);
  return;
}



/* ===== UNIT END 0042ed44_atsha204a_get_data_zone_handle ===== */
/* ===== UNIT BEGIN 0042eef8_atsha204a_set_data_zone_handle BYTES=1736 SHA256=ce633514c5d4b14c02501ce34a526e1a553f103cdb8330d424111ac408049ba8 ===== */
/* 0042eef8 atsha204a_set_data_zone_handle */

void atsha204a_set_data_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  undefined1 status_saved;
  void *p_zone_buf;
  int slot_offset;
  int slot_idx;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define result_resp (*( undefined1 (*)[12] )( __frame + 0 ))
  result_resp[0] = 0;
  oled_disable();
  if (*(char *)(req_payload + 0xf) == '\0') {
    p_zone_buf = memcpy(&g_atsha_data_zone0_buf,(void *)(req_payload + 0x10),0x100);
    slot_idx = 0;
    slot_offset = 0;
    status_saved = result_resp[0];
    do {
      result_resp[0] = status_saved;
      slot_offset = atsha204a_write_slot(slot_idx,(int)p_zone_buf + slot_offset);
      result_resp[0] = (undefined1)slot_offset;
      if (slot_offset != 0) break;
      slot_idx = slot_idx + 1;
      slot_offset = slot_idx * 0x20;
      status_saved = 0;
    } while (slot_idx != 8);
  }
  else if (*(char *)(req_payload + 0xf) == '\x01') {
    slot_idx = 8;
    memcpy(&g_atsha_data_zone1_buf,(void *)(req_payload + 0x10),0x100);
    slot_offset = 0x100;
    status_saved = result_resp[0];
    do {
      result_resp[0] = status_saved;
      slot_offset = atsha204a_write_slot(slot_idx,&g_atsha_data_zone0_buf + slot_offset);
      result_resp[0] = (undefined1)slot_offset;
      if (slot_offset != 0) break;
      slot_idx = slot_idx + 1;
      slot_offset = slot_idx * 0x20;
      status_saved = 0;
    } while (slot_idx != 0x10);
  }
  oled_enable();
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140b,result_resp,1);
  return;
}



/* ===== UNIT END 0042eef8_atsha204a_set_data_zone_handle ===== */
/* ===== UNIT BEGIN 0042f020_atsha204a_lock_config_zone_handle BYTES=613 SHA256=5ac0a47a78987e8aea144791b7493acac827a7a65322e58b66e8324a8fcd6d0e ===== */
/* 0042f020 atsha204a_lock_config_zone_handle */

void atsha204a_lock_config_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define result_buf (*( undefined1 (*)[8] )( __frame + 0 ))
  result_buf[0] = 0;
  oled_disable();
  result_buf[0] = atsha204a_lock_config_zone();
  oled_enable();
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140c,result_buf,1);
  return;
}



/* ===== UNIT END 0042f020_atsha204a_lock_config_zone_handle ===== */
/* ===== UNIT BEGIN 0042f084_atsha204a_lock_data_zone_handle BYTES=607 SHA256=0d639d717e001d4cacbdafde8de8488635464e6739b1dc273ff3ce989fa57851 ===== */
/* 0042f084 atsha204a_lock_data_zone_handle */

void atsha204a_lock_data_zone_handle(undefined4 cmd_ctx,int req_payload)

{
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define result_buf (*( undefined1 (*)[8] )( __frame + 0 ))
  result_buf[0] = 0;
  oled_disable();
  result_buf[0] = atsha204a_lock_data_zone();
  oled_enable();
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140d,result_buf,1);
  return;
}



/* ===== UNIT END 0042f084_atsha204a_lock_data_zone_handle ===== */
/* ===== UNIT BEGIN 0042f0e8_atsha204a_watchdog BYTES=3724 SHA256=5735a920a6f61665a8ec089749bd64c48760393a697bee27baa513f94ddee402 ===== */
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
          status = atcab_nonce_rand(p_nonce_words,p_tmp_buf);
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



/* ===== UNIT END 0042f0e8_atsha204a_watchdog ===== */
/* ===== UNIT BEGIN 0042f2b0_atsha204a_check_handle BYTES=630 SHA256=798fc71da36abdc1d0a6a4b53da4d465c084cdcae144b6f5d7f4b125e0a2dd3b ===== */
/* 0042f2b0 atsha204a_check_handle */

void atsha204a_check_handle(undefined4 cmd_ctx,int req_payload)

{
  int watchdog_status;
  undefined1 sendcfg_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define result_buf (*( undefined1 (*)[8] )( __frame + 0 ))
  result_buf[0] = 1;
  watchdog_status = atsha204a_watchdog();
  if (watchdog_status == 0) {
    result_buf[0] = 0;
  }
  protocol_sendcfg_receiver
            (sendcfg_buf,*(undefined1 *)(req_payload + 8),*(byte *)(req_payload + 9) >> 5,
             *(byte *)(req_payload + 9) & 0x1f);
  protocol_send_v0(sendcfg_buf,0x140f,result_buf,1);
  return;
}



/* ===== UNIT END 0042f2b0_atsha204a_check_handle ===== */
/* ===== UNIT BEGIN 00437770_atcah_include_data BYTES=1765 SHA256=ab82055bb531e22a91f5958cdf44f55c7e01ac7c3891626146eac872457b6450 ===== */
/* 00437770 atcah_include_data */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcah_include_data(int_u *include_params)

{
  int pos;
  undefined1 *data_ptr;
  void *dest_ptr;
  
  dest_ptr = (void *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x10) == 0) {
    if ((*(byte *)(include_params + 3) & 0x20) == 0) {
      memset(dest_ptr,0,8);
    }
    else {
      memcpy(dest_ptr,(void *)include_params[1],8);
    }
    pos = *include_params;
    *include_params = pos + 8;
    *(undefined1 *)(pos + 8) = 0;
    *(undefined1 *)(pos + 9) = 0;
    *(undefined1 *)(pos + 10) = 0;
    pos = *include_params + 3;
  }
  else {
    memcpy(dest_ptr,(void *)include_params[1],0xb);
    pos = *include_params + 0xb;
  }
  *include_params = pos;
  data_ptr = (undefined1 *)*include_params;
  *include_params = (int)(data_ptr + 1);
  *data_ptr = *(undefined1 *)(include_params[2] + 8);
  data_ptr = (undefined1 *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x40) == 0) {
    *data_ptr = 0;
    data_ptr[1] = 0;
    data_ptr[2] = 0;
    data_ptr[3] = 0;
  }
  else {
    memcpy(data_ptr,(void *)(include_params[2] + 4),4);
  }
  pos = *include_params;
  *include_params = pos + 5;
  *(undefined1 *)(pos + 4) = *(undefined1 *)include_params[2];
  data_ptr = (undefined1 *)*include_params;
  *include_params = (int)(data_ptr + 1);
  *data_ptr = *(undefined1 *)(include_params[2] + 1);
  data_ptr = (undefined1 *)*include_params;
  if ((*(byte *)(include_params + 3) & 0x40) == 0) {
    *data_ptr = 0;
    data_ptr[1] = 0;
  }
  else {
    pos = include_params[2];
    *data_ptr = *(undefined1 *)(pos + 2);
    data_ptr[1] = *(undefined1 *)(pos + 3);
  }
  *include_params = *include_params + 2;
  return;
}



/* ===== UNIT END 00437770_atcah_include_data ===== */
/* ===== UNIT BEGIN 004378fc_atcah_nonce BYTES=1983 SHA256=c2c355c55daa3eaa0fda1e6efca098f07d156f0d7b6f18890ac77e7e5661964d ===== */
/* 004378fc atcah_nonce */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_nonce(byte *nonce_params)

{
  byte mode;
  int tempkey;
  ushort tempkey_flags;
  void *nonce_in;
  void *digest_out;
  undefined1 hash_input [32];
  undefined1 num_in [20];
  unsigned char __pad16[16]; unsigned char __frame[38];
#define nonce_cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define nonce_cmd_mode (*( byte * )( __frame + 1 ))
#define nonce_cmd_param_lo (*( undefined1 * )( __frame + 2 ))

  digest_out = *(void **)(nonce_params + 0xc);
  if ((digest_out == (void *)0x0) || (nonce_in = *(void **)(nonce_params + 4), nonce_in == (void *)0x0)) {
    return 0xe2;
  }
  mode = *nonce_params;
  if (3 < mode) {
    return 0xe2;
  }
  if (mode == 2) {
    return 0xe2;
  }
  if (mode < 2) {
    if (*(void **)(nonce_params + 8) == (void *)0x0) {
      return 0xe2;
    }
    memcpy(hash_input,*(void **)(nonce_params + 8),0x20);
    memcpy(num_in,nonce_in,0x14);
    nonce_cmd_opcode = 0x16;
    nonce_cmd_param_lo = 0;
    nonce_cmd_mode = mode;
    atcac_sw_sha2_256(hash_input,0x37,digest_out);
    tempkey = *(int_u *)(nonce_params + 0xc);
    tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xf7ff;
  }
  else {
    if (mode != 3) goto LAB_004379e8;
    memcpy(digest_out,nonce_in,0x20);
    tempkey = *(int_u *)(nonce_params + 0xc);
    tempkey_flags = *(ushort *)(tempkey + 0x20) | 0x800;
  }
  *(ushort *)(tempkey + 0x20) = tempkey_flags;
LAB_004379e8:
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfff;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfbff
  ;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfeff
  ;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) | 0x80;
  return 0;
}



/* ===== UNIT END 004378fc_atcah_nonce ===== */
/* ===== UNIT BEGIN 00437a70_atcah_mac BYTES=2679 SHA256=317b2fff3baac91ebd4e40abc7f347fe5b3dd8905d2291d7814e2682f79505d5 ===== */
/* 00437a70 atcah_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_mac(byte *mac_params)

{
  byte mode;
  int tempkey;
  void *data_ptr;
  undefined1 key_block [32];
  undefined1 challenge_block [32];
  unsigned char __pad16[16]; unsigned char __frame[112];
#define mac_cmd_count (*( undefined1 * )( __frame + 0 ))
#define mac_cmd_mode (*( byte * )( __frame + 1 ))
#define mac_cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define mac_cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define mac_out_ptr (*( int_u * )( __frame + 28 ))
#define other_data_ptr (*( int_u * )( __frame + 32 ))
#define mac_mode (*( byte * )( __frame + 36 ))

  undefined1 include_data_buf [20];
  undefined1 *include_data_ptr;

  mac_out_ptr = *(int_u *)(mac_params + 0xc);
  mode = *mac_params;
  other_data_ptr = *(int_u *)(mac_params + 0x10);
  if (*(int_u *)(mac_params + 0x14) != 0) {
    if ((mode & 0x88) != 0) {
      return 0xe2;
    }
    if (((mode & 2) == 0) && (*(int_u *)(mac_params + 8) == 0)) {
      return 0xe2;
    }
    if (((mode & 1) == 0) && (*(int_u *)(mac_params + 4) == 0)) {
      return 0xe2;
    }
    if (((((mode & 3) == 0) || (*(int_u *)(mac_params + 0x18) != 0)) &&
        (((mode & 0x30) == 0 || (mac_out_ptr != 0)))) && (((mode & 0x40) == 0 || (other_data_ptr != 0)))) {
      if ((mode & 3) != 0) {
        tempkey = *(int_u *)(mac_params + 0x18);
        if (((*(uint *)(tempkey + 0x20) & 0x1800000) != 0x800000) ||
           (((*(uint *)(tempkey + 0x20) >> 0x1b ^ (uint)(mode >> 2)) & 1) != 0)) {
          *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
          return 0xf4;
        }
      }
      if ((mode & 2) == 0) {
        data_ptr = *(void **)(mac_params + 8);
      }
      else {
        data_ptr = *(void **)(mac_params + 0x18);
      }
      mac_mode = mode;
      memcpy(key_block,data_ptr,0x20);
      if ((mode & 1) == 0) {
        data_ptr = *(void **)(mac_params + 4);
      }
      else {
        data_ptr = *(void **)(mac_params + 0x18);
      }
      memcpy(challenge_block,data_ptr,0x20);
      mac_cmd_count = 8;
      mac_cmd_key_lo = (undefined1)*(undefined2 *)(mac_params + 2);
      mac_cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(mac_params + 2) >> 8);
      include_data_ptr = include_data_buf;
      mac_cmd_mode = mode;
      atcah_include_data(&include_data_ptr);
      atcac_sw_sha2_256(key_block,0x58,*(undefined4 *)(mac_params + 0x14));
      tempkey = *(int_u *)(mac_params + 0x18);
      if (tempkey != 0) {
        *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
      }
      return 0;
    }
  }
  return 0xe2;
}



/* ===== UNIT END 00437a70_atcah_mac ===== */
/* ===== UNIT BEGIN 00437c40_atcah_check_mac BYTES=3740 SHA256=9b26cb8344e48ec363ed7b90fd8b5ae153de445f0b49702e23c860b641e21481 ===== */
/* 00437c40 atcah_check_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_check_mac(byte *checkmac_params)

{
  byte mode;
  void *key_ptr;
  void *other_data;
  undefined1 *num_in;
  int mac_out;
  undefined1 key_block [32];
  undefined1 challenge_block [32];
  undefined1 other_data4 [4];
  undefined1 other_data8 [8];
  unsigned char __pad16[16]; unsigned char __frame[39];
#define other_b4 (*( undefined1 * )( __frame + 0 ))
#define other_b5 (*( undefined1 * )( __frame + 1 ))
#define other_b6 (*( undefined1 * )( __frame + 2 ))
#define num_in_b8 (*( undefined1 * )( __frame + 3 ))
#define num_in_b0 (*( undefined1 * )( __frame + 8 ))
#define num_in_b1 (*( undefined1 * )( __frame + 9 ))
#define other_b11 (*( undefined1 * )( __frame + 10 ))
#define other_b12 (*( undefined1 * )( __frame + 11 ))

  undefined1 other_data_tail [4];

  if ((((checkmac_params != (byte *)0x0) && (other_data = *(void **)(checkmac_params + 0x10), other_data != (void *)0x0)) &&
      (num_in = *(undefined1 **)(checkmac_params + 4), num_in != (undefined1 *)0x0)) &&
     (mac_out = *(int_u *)(checkmac_params + 0xc), mac_out != 0)) {
    mode = *checkmac_params;
    if ((((mode & 3) == 0) && (((mode & 0xfb) != 1 || (*(int_u *)(checkmac_params + 0x1c) == 0)))) ||
       (*(int_u *)(checkmac_params + 0x20) != 0)) {
      if (((mode & 2) == 0) && (*(int_u *)(checkmac_params + 0x18) == 0)) {
        return 0xe2;
      }
      if (((mode & 1) == 0) && (*(int_u *)(checkmac_params + 8) == 0)) {
        return 0xe2;
      }
      if (((mode & 0x20) != 0) && (*(int_u *)(checkmac_params + 0x14) == 0)) {
        return 0xe2;
      }
      if ((mode & 3) != 0) {
        if ((*(uint *)(*(int_u *)(checkmac_params + 0x20) + 0x20) & 0x800000) == 0) {
          return 0xf4;
        }
        if ((mode >> 2 & 1) != (*(uint *)(*(int_u *)(checkmac_params + 0x20) + 0x20) >> 0x1b & 1)) {
          return 0xf4;
        }
      }
      memset(key_block,0,0x58);
      if ((mode & 2) == 0) {
        key_ptr = *(void **)(checkmac_params + 0x18);
      }
      else {
        key_ptr = *(void **)(checkmac_params + 0x20);
      }
      memcpy(key_block,key_ptr,0x20);
      if ((mode & 1) == 0) {
        key_ptr = *(void **)(checkmac_params + 8);
      }
      else {
        key_ptr = *(void **)(checkmac_params + 0x20);
      }
      memcpy(challenge_block,key_ptr,0x20);
      memcpy(other_data4,other_data,4);
      if ((mode & 0x20) != 0) {
        memcpy(other_data8,*(void **)(checkmac_params + 0x14),8);
      }
      other_b4 = *(undefined1 *)((int)other_data + 4);
      other_b5 = *(undefined1 *)((int)other_data + 5);
      other_b6 = *(undefined1 *)((int)other_data + 6);
      num_in_b8 = num_in[8];
      memcpy(other_data_tail,(void *)((int)other_data + 7),4);
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      other_b11 = *(undefined1 *)((int)other_data + 0xb);
      other_b12 = *(undefined1 *)((int)other_data + 0xc);
      atcac_sw_sha2_256(key_block,0x58,mac_out);
      if ((*checkmac_params & 0xfb) != 1) {
        return 0;
      }
      if (*(void **)(checkmac_params + 0x1c) == (void *)0x0) {
        return 0;
      }
      memcpy(*(void **)(checkmac_params + 0x20),*(void **)(checkmac_params + 0x1c),0x20);
      *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) & 0xfbff;
      *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) | 0x800;
      *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) =
           *(ushort *)(*(int_u *)(checkmac_params + 0x20) + 0x20) | 0x80;
      return 0;
    }
  }
  return 0xe2;
}



/* ===== UNIT END 00437c40_atcah_check_mac ===== */
/* ===== UNIT BEGIN 00437ef0_atcah_hmac BYTES=3049 SHA256=1aa397f3ff6ea8a465d824bce226751ada179b2c571e0689c33dc1da15445dd4 ===== */
/* 00437ef0 atcah_hmac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_hmac(byte *hmac_params)

{
  byte mode;
  int tempkey;
  byte *block_ptr;
  int key_ptr;
  byte *source_ptr;
  unsigned char __pad16[16]; unsigned char __frame[344];
#define hmac_block (*( byte (*)[32] )( __frame + 0 ))
#define hmac_cmd_opcode (*( undefined1 * )( __frame + 128 ))
#define hmac_cmd_mode (*( byte * )( __frame + 129 ))
#define hmac_cmd_key_lo (*( undefined1 * )( __frame + 130 ))
#define hmac_cmd_key_hi (*( undefined1 * )( __frame + 131 ))
#define num_in_word (*( undefined4 * )( __frame + 156 ))
#define other_data_word (*( undefined4 * )( __frame + 160 ))
#define hmac_mode (*( byte * )( __frame + 164 ))
  undefined1 pad_block [32];
  undefined1 inner_digest [32];
  undefined1 tempkey_digest [32];

  undefined1 include_buf [20];
  undefined1 *include_data_ptr;

  if (((*(int_u *)(hmac_params + 0x10) != 0) && (key_ptr = *(int_u *)(hmac_params + 4), key_ptr != 0)) &&
     (tempkey = *(int_u *)(hmac_params + 0x14), tempkey != 0)) {
    mode = *hmac_params;
    if ((mode & 0x8b) != 0) {
      return 0xe2;
    }
    if (((mode & 0x30) != 0) && (*(int_u *)(hmac_params + 8) == 0)) {
      return 0xe2;
    }
    if (*(int_u *)(hmac_params + 0xc) != 0) {
      if (((*(uint *)(tempkey + 0x20) & 0x1800000) != 0x800000) ||
         (((*(uint *)(tempkey + 0x20) >> 0x1b ^ (uint)(mode >> 2)) & 1) != 0)) {
        *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
        return 0xf4;
      }
      tempkey = 0;
      do {
        block_ptr = hmac_block + tempkey;
        source_ptr = (byte *)(key_ptr + tempkey);
        tempkey = tempkey + 1;
        *block_ptr = *source_ptr ^ 0x36;
      } while (tempkey != 0x20);
      memset(pad_block,0x36,0x20);
      memset(inner_digest,0,0x20);
      memcpy(tempkey_digest,*(void **)(hmac_params + 0x14),0x20);
      hmac_cmd_key_lo = (undefined1)*(undefined2 *)(hmac_params + 2);
      hmac_cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(hmac_params + 2) >> 8);
      num_in_word = *(undefined4 *)(hmac_params + 8);
      hmac_cmd_opcode = 0x11;
      hmac_cmd_mode = *hmac_params;
      other_data_word = *(undefined4 *)(hmac_params + 0xc);
      include_data_ptr = include_buf;
      hmac_mode = hmac_cmd_mode;
      atcah_include_data(&include_data_ptr);
      atcac_sw_sha2_256(hmac_block,0x98,*(undefined4 *)(hmac_params + 0x10));
      key_ptr = 0;
      do {
        block_ptr = hmac_block + key_ptr;
        source_ptr = (byte *)(*(int_u *)(hmac_params + 4) + key_ptr);
        key_ptr = key_ptr + 1;
        *block_ptr = *source_ptr ^ 0x5c;
      } while (key_ptr != 0x20);
      memset(pad_block,0x5c,0x20);
      memcpy(inner_digest,*(void **)(hmac_params + 0x10),0x20);
      atcac_sw_sha2_256(hmac_block,0x60,*(undefined4 *)(hmac_params + 0x10));
      *(ushort *)(*(int_u *)(hmac_params + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(hmac_params + 0x14) + 0x20) & 0xff7f;
      return 0;
    }
  }
  return 0xe2;
}



/* ===== UNIT END 00437ef0_atcah_hmac ===== */
/* ===== UNIT BEGIN 004380f0_atcah_gen_dig BYTES=3237 SHA256=85a434efc3f70995e87d2f1fbaa1d12e900cdc2c69a9559efc4607ac677d551f ===== */
/* 004380f0 atcah_gen_dig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_gen_dig(byte *gen_dig_params)

{
  byte mode;
  int tempkey;
  undefined4 status;
  ushort tempkey_flags;
  void *tempkey_digest;
  undefined1 *num_in;
  void *tempkey_out;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[37];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 key_digest_buf [36];
  
  num_in = *(undefined1 **)(gen_dig_params + 8);
  if ((num_in == (undefined1 *)0x0) || (tempkey_out = *(void **)(gen_dig_params + 0x14), tempkey_out == (void *)0x0))
  {
LAB_00438310:
    status = 0xe2;
  }
  else {
    mode = *gen_dig_params;
    if (mode == 3) {
LAB_00438160:
      if (*(void **)(gen_dig_params + 0x10) == (void *)0x0) goto LAB_00438310;
      if (5 < mode) {
        return 0xe2;
      }
      if ((mode != 3) || (-1 < *(short_u *)(gen_dig_params + 2))) goto LAB_004381ac;
      memcpy(tempkey_digest_buf,*(void **)(gen_dig_params + 0x10),0x20);
LAB_004381f0:
      cmd_opcode = 0x15;
      cmd_key_lo = (undefined1)*(undefined2 *)(gen_dig_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(gen_dig_params + 2) >> 8);
      cmd_mode = mode;
    }
    else {
      if (*(int_u *)(gen_dig_params + 0xc) == 0) goto LAB_00438310;
      if (mode == 2) {
        if (gen_dig_params[4] != 0) goto LAB_00438160;
      }
      else if (5 < mode) {
        return 0xe2;
      }
LAB_004381ac:
      memcpy(tempkey_digest_buf,*(void **)(gen_dig_params + 0xc),0x20);
      if ((mode != 2) || (gen_dig_params[4] == 0)) goto LAB_004381f0;
      memcpy(&cmd_opcode,*(void **)(gen_dig_params + 0x10),4);
    }
    num_in_b8 = num_in[8];
    num_in_b0 = *num_in;
    num_in_b1 = num_in[1];
    memset(pad_zero,0,0x19);
    if ((mode == 3) && (-1 < *(short_u *)(gen_dig_params + 2))) {
      tempkey_digest = *(void **)(gen_dig_params + 0x10);
    }
    else {
      tempkey_digest = tempkey_out;
    }
    memcpy(key_digest_buf,tempkey_digest,0x20);
    atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey_out);
    *(ushort *)(*(int_u *)(gen_dig_params + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(gen_dig_params + 0x14) + 0x20) | 0x80;
    tempkey = *(int_u *)(gen_dig_params + 0x14);
    if ((*gen_dig_params == 2) && (*(ushort *)(gen_dig_params + 2) < 0x10)) {
      *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) | 0x400;
      tempkey = *(int_u *)(gen_dig_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xfff | (ushort)gen_dig_params[3] << 0xc;
    }
    else {
      *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xfbff;
      tempkey = *(int_u *)(gen_dig_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xfff;
    }
    *(ushort *)(tempkey + 0x20) = tempkey_flags;
    status = 0;
  }
  return status;
}



/* ===== UNIT END 004380f0_atcah_gen_dig ===== */
/* ===== UNIT BEGIN 00438330_atcah_gen_mac BYTES=2512 SHA256=0a85513f43856028c4d6c9358d927f52a125653c6a546e5b780faac32cdb3f0d ===== */
/* 00438330 atcah_gen_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_gen_mac(char *gen_mac_params)

{
  undefined4 status;
  undefined1 *num_in;
  int tempkey_ptr;
  ushort tempkey_flags;
  void *tempkey;
  void *key_digest;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[34];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 key_digest_buf [32];
  
  key_digest = *(void **)(gen_mac_params + 0xc);
  if ((key_digest == (void *)0x0) || (tempkey = *(void **)(gen_mac_params + 0x14), tempkey == (void *)0x0)) {
    status = 0xe2;
  }
  else if ((*(uint *)((int)tempkey + 0x20) & 0x1800000) == 0x800000) {
    memcpy(tempkey_digest_buf,tempkey,0x20);
    cmd_opcode = 0x12;
    cmd_mode = *gen_mac_params;
    cmd_key_lo = (undefined1)*(undefined2 *)(gen_mac_params + 2);
    cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(gen_mac_params + 2) >> 8);
    num_in = *(undefined1 **)(gen_mac_params + 8);
    num_in_b8 = num_in[8];
    num_in_b0 = *num_in;
    num_in_b1 = num_in[1];
    memset(pad_zero,0,0x19);
    memcpy(key_digest_buf,key_digest,0x20);
    atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey);
    *(ushort *)(*(int_u *)(gen_mac_params + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(gen_mac_params + 0x14) + 0x20) | 0x80;
    tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
    if ((*gen_mac_params == '\x02') && (*(ushort *)(gen_mac_params + 2) < 0x10)) {
      *(ushort *)(tempkey_ptr + 0x20) = *(ushort *)(tempkey_ptr + 0x20) | 0x400;
      tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey_ptr + 0x20) & 0xfff | (ushort)(byte)gen_mac_params[3] << 0xc;
    }
    else {
      *(ushort *)(tempkey_ptr + 0x20) = *(ushort *)(tempkey_ptr + 0x20) & 0xfbff;
      tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey_ptr + 0x20) & 0xfff;
    }
    *(ushort *)(tempkey_ptr + 0x20) = tempkey_flags;
    status = 0;
  }
  else {
    *(ushort *)((int)tempkey + 0x20) = *(ushort *)((int)tempkey + 0x20) & 0xff7f;
    status = 0xf4;
  }
  return status;
}



/* ===== UNIT END 00438330_atcah_gen_mac ===== */
/* ===== UNIT BEGIN 004384cc_atcah_write_auth_mac BYTES=2287 SHA256=0ded178260200e6625c83b9d5fa54101e93abe20b74024695147f62cb96faaaa ===== */
/* 004384cc atcah_write_auth_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_write_auth_mac(undefined1 *write_auth_params)

{
  int tempkey;
  undefined4 status;
  undefined1 *num_in;
  byte *enc_data_ptr;
  byte *tempkey_byte_ptr;
  byte *data_byte_ptr;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[34];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 data_block [36];
  
  if ((*(int_u *)(write_auth_params + 8) == 0) || (tempkey = *(int_u *)(write_auth_params + 0x14), tempkey == 0)) {
    status = 0xe2;
  }
  else if ((*(uint *)(tempkey + 0x20) & 0x1800000) == 0x800000) {
    tempkey = 0;
    do {
      data_byte_ptr = (byte *)(*(int_u *)(write_auth_params + 8) + tempkey);
      tempkey_byte_ptr = (byte *)(*(int_u *)(write_auth_params + 0x14) + tempkey);
      enc_data_ptr = (byte *)(*(int_u *)(write_auth_params + 0xc) + tempkey);
      tempkey = tempkey + 1;
      *enc_data_ptr = *data_byte_ptr ^ *tempkey_byte_ptr;
    } while (tempkey != 0x20);
    tempkey = *(int_u *)(write_auth_params + 0x10);
    if (tempkey == 0) {
      status = 0;
    }
    else {
      memcpy(tempkey_digest_buf,*(void **)(write_auth_params + 0x14),0x20);
      cmd_opcode = 0x12;
      cmd_mode = *write_auth_params;
      cmd_key_lo = (undefined1)*(undefined2 *)(write_auth_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(write_auth_params + 2) >> 8);
      num_in = *(undefined1 **)(write_auth_params + 4);
      num_in_b8 = num_in[8];
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      memset(pad_zero,0,0x19);
      memcpy(data_block,*(void **)(write_auth_params + 8),0x20);
      atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey);
      status = 0;
    }
  }
  else {
    *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
    status = 0xf4;
  }
  return status;
}



/* ===== UNIT END 004384cc_atcah_write_auth_mac ===== */
/* ===== UNIT BEGIN 00438618_atcah_privwrite_auth_mac BYTES=2807 SHA256=4b00b161d537e58c48e11a25b4ca32b9492d17c7af779c1b306521d038020b49 ===== */
/* 00438618 atcah_privwrite_auth_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_privwrite_auth_mac(undefined1 *privwrite_params)

{
  int tempkey;
  undefined4 status;
  undefined1 *num_in;
  byte *enc_data_ptr;
  byte *tempkey_byte_ptr;
  byte *data_byte_ptr;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[108];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))
#define tempkey_sha256 (*( byte (*)[36] )( __frame + 64 ))

  undefined1 pad_zero [21];
  undefined1 priv_key_tail [4];
  byte sha256_digest [32];

  if ((*(int_u *)(privwrite_params + 8) == 0) || (tempkey = *(int_u *)(privwrite_params + 0x14), tempkey == 0)) {
    status = 0xe2;
  }
  else if ((*(uint *)(tempkey + 0x20) & 0x1800000) == 0x800000) {
    tempkey = 0;
    do {
      data_byte_ptr = (byte *)(*(int_u *)(privwrite_params + 8) + tempkey);
      tempkey_byte_ptr = (byte *)(*(int_u *)(privwrite_params + 0x14) + tempkey);
      enc_data_ptr = (byte *)(*(int_u *)(privwrite_params + 0xc) + tempkey);
      tempkey = tempkey + 1;
      *enc_data_ptr = *data_byte_ptr ^ *tempkey_byte_ptr;
    } while (tempkey != 0x20);
    atcac_sw_sha2_256(*(undefined4 *)(privwrite_params + 0x14),0x20,tempkey_sha256);
    tempkey = 0x20;
    do {
      data_byte_ptr = (byte *)(*(int_u *)(privwrite_params + 8) + tempkey);
      enc_data_ptr = sha256_digest + tempkey;
      tempkey_byte_ptr = (byte *)(*(int_u *)(privwrite_params + 0xc) + tempkey);
      tempkey = tempkey + 1;
      *tempkey_byte_ptr = *data_byte_ptr ^ *enc_data_ptr;
    } while (tempkey != 0x24);
    tempkey = *(int_u *)(privwrite_params + 0x10);
    if (tempkey == 0) {
      status = 0;
    }
    else {
      memcpy(tempkey_digest_buf,*(void **)(privwrite_params + 0x14),0x20);
      cmd_opcode = 0x46;
      cmd_mode = *privwrite_params;
      cmd_key_lo = (undefined1)*(undefined2 *)(privwrite_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(privwrite_params + 2) >> 8);
      num_in = *(undefined1 **)(privwrite_params + 4);
      num_in_b8 = num_in[8];
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      memset(pad_zero,0,0x15);
      memcpy(priv_key_tail,*(void **)(privwrite_params + 8),0x24);
      atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey);
      status = 0;
    }
  }
  else {
    *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
    status = 0xf4;
  }
  return status;
}



/* ===== UNIT END 00438618_atcah_privwrite_auth_mac ===== */
/* ===== UNIT BEGIN 004387ac_atcah_derive_key BYTES=2127 SHA256=a078047fe486bbbc09839cf948ab74210904fb5e63ed490c75b279a9f4358e8e ===== */
/* 004387ac atcah_derive_key */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_derive_key(byte *derive_params)

{
  byte mode;
  ushort key_id;
  undefined4 status;
  undefined1 *num_in;
  void *tempkey;
  int digest_out;
  undefined1 input_block [32];
  unsigned char __pad16[16]; unsigned char __frame[44];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 tempkey_digest [32];
  
  if (*(void **)(derive_params + 8) == (void *)0x0) {
    status = 0xe2;
  }
  else {
    digest_out = *(int_u *)(derive_params + 0xc);
    status = 0xe2;
    if ((((digest_out != 0) && (tempkey = *(void **)(derive_params + 0x10), tempkey != (void *)0x0)) &&
        (mode = *derive_params, (mode & 0xfb) == 0)) && (key_id = *(ushort *)(derive_params + 2), key_id < 0x10)
       ) {
      if (((*(uint *)((int)tempkey + 0x20) & 0x1800000) == 0x800000) &&
         (((*(uint *)((int)tempkey + 0x20) >> 0x1b ^ (uint)(mode >> 2)) & 1) == 0)) {
        memcpy(input_block,*(void **)(derive_params + 8),0x20);
        cmd_opcode = 0x1c;
        num_in = *(undefined1 **)(derive_params + 4);
        cmd_key_lo = (undefined1)key_id;
        cmd_key_hi = 0;
        num_in_b8 = num_in[8];
        num_in_b0 = *num_in;
        num_in_b1 = num_in[1];
        cmd_mode = mode;
        memset(pad_zero,0,0x19);
        memcpy(tempkey_digest,tempkey,0x20);
        atcac_sw_sha2_256(input_block,0x60,digest_out);
        *(ushort *)(*(int_u *)(derive_params + 0x10) + 0x20) =
             *(ushort *)(*(int_u *)(derive_params + 0x10) + 0x20) & 0xff7f;
        status = 0;
      }
      else {
        *(ushort *)((int)tempkey + 0x20) = *(ushort *)((int)tempkey + 0x20) & 0xff7f;
        status = 0xf4;
      }
    }
  }
  return status;
}



/* ===== UNIT END 004387ac_atcah_derive_key ===== */
/* ===== UNIT BEGIN 00438910_atcah_derive_key_mac BYTES=1526 SHA256=8616a9f74af1d28f2c7050f35adfb44ff66ddbdd69f7b71cc4534d53f3e088f3 ===== */
/* 00438910 atcah_derive_key_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_derive_key_mac(byte *derive_key_mac_params)

{
  byte mode;
  ushort key_id;
  undefined4 status;
  undefined1 *num_in;
  int digest_out;
  undefined1 input_block [32];
  unsigned char __pad16[16]; unsigned char __frame[44];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  if ((*(void **)(derive_key_mac_params + 8) == (void *)0x0) || (digest_out = *(int_u *)(derive_key_mac_params + 0xc), digest_out == 0)) {
    status = 0xe2;
  }
  else {
    mode = *derive_key_mac_params;
    status = 0xe2;
    if ((mode & 0xfb) == 0) {
      key_id = *(ushort *)(derive_key_mac_params + 2);
      if (key_id < 0x10) {
        memcpy(input_block,*(void **)(derive_key_mac_params + 8),0x20);
        cmd_opcode = 0x1c;
        num_in = *(undefined1 **)(derive_key_mac_params + 4);
        cmd_key_lo = (undefined1)key_id;
        cmd_key_hi = 0;
        num_in_b8 = num_in[8];
        num_in_b0 = *num_in;
        num_in_b1 = num_in[1];
        cmd_mode = mode;
        atcac_sw_sha2_256(input_block,0x27,digest_out);
        status = 0;
      }
    }
  }
  return status;
}



/* ===== UNIT END 00438910_atcah_derive_key_mac ===== */
/* ===== UNIT BEGIN 004389e0_atcah_decrypt BYTES=828 SHA256=100b59deee4929367442051f2ca1fe94ffb46ecb6d1cee177417c90649487ac3 ===== */
/* 004389e0 atcah_decrypt */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_decrypt(int_u *decrypt_params)

{
  int tempkey;
  byte *data_ptr;
  byte *tempkey_byte_ptr;
  
  if ((*decrypt_params == 0) || (tempkey = decrypt_params[1], tempkey == 0)) {
    return 0xe2;
  }
  if ((*(uint *)(tempkey + 0x20) & 0xd800000) != 0x4800000) {
    *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xff7f;
    return 0xf4;
  }
  tempkey = 0;
  do {
    data_ptr = (byte *)(*decrypt_params + tempkey);
    tempkey_byte_ptr = (byte *)(decrypt_params[1] + tempkey);
    tempkey = tempkey + 1;
    *data_ptr = *data_ptr ^ *tempkey_byte_ptr;
  } while (tempkey != 0x20);
  *(ushort *)(decrypt_params[1] + 0x20) = *(ushort *)(decrypt_params[1] + 0x20) & 0xff7f;
  return 0;
}



/* ===== UNIT END 004389e0_atcah_decrypt ===== */
/* ===== UNIT BEGIN 00438a88_atcah_sha256 BYTES=218 SHA256=619af86015781a6fef31bda2f66ae02f1f8f12660501244c72c3ad784144bf74 ===== */
/* 00438a88 atcah_sha256 */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void atcah_sha256(undefined4 length,undefined4 data)

{
  atcac_sw_sha2_256(data,length);
  return;
}



/* ===== UNIT END 00438a88_atcah_sha256 ===== */
/* ===== UNIT BEGIN 00438a98_atcah_gen_key_msg BYTES=2289 SHA256=ed01736a21c25cbe1839bc1dfa6657d8732b454328e8df0b498f42029d32072a ===== */
/* 00438a98 atcah_gen_key_msg */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_gen_key_msg(byte *gen_key_params)

{
  undefined1 *other_data;
  undefined1 *num_in;
  void *tempkey;
  size_t data_len;
  void *priv_data;
  undefined1 hash_block [32];
  unsigned char __pad16[16]; unsigned char __frame[80];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_other0 (*( undefined1 * )( __frame + 1 ))
#define cmd_other1 (*( undefined1 * )( __frame + 2 ))
#define cmd_other2 (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 priv_key_tail [4];
  
  if (gen_key_params != (byte *)0x0) {
    priv_data = *(void **)(gen_key_params + 4);
    if (priv_data == (void *)0x0) {
      return 0xe2;
    }
    num_in = *(undefined1 **)(gen_key_params + 0x10);
    if (num_in == (undefined1 *)0x0) {
      return 0xe2;
    }
    tempkey = *(void **)(gen_key_params + 0x14);
    if (tempkey == (void *)0x0) {
      return 0xe2;
    }
    data_len = *(size_t *)(gen_key_params + 8);
    if (0x57 < data_len - 1) {
      return 0xe2;
    }
    memset(hash_block,0,0x80);
    memcpy(hash_block,tempkey,0x20);
    cmd_opcode = 0x40;
    if ((*gen_key_params & 0x10) == 0) {
      return 0;
    }
    other_data = *(undefined1 **)(gen_key_params + 0xc);
    if (other_data != (undefined1 *)0x0) {
      cmd_other0 = *other_data;
      cmd_other1 = other_data[1];
      cmd_other2 = other_data[2];
      num_in_b8 = num_in[8];
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      memcpy(priv_key_tail + -data_len,priv_data,data_len);
      atcac_sw_sha2_256(hash_block,0x80,tempkey);
      *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) & 0xfbff;
      *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) | 0x200;
      *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) =
           *(ushort *)(*(int_u *)(gen_key_params + 0x14) + 0x20) & 0xfff | (ushort)gen_key_params[3] << 0xc;
      return 0;
    }
  }
  return 0xe2;
}



/* ===== UNIT END 00438a98_atcah_gen_key_msg ===== */
/* ===== UNIT BEGIN 00438c30_atcah_config_to_sign_internal BYTES=1010 SHA256=80b2b6db4b1569a02b13b83fe12742378af0647153a8b1efc023bba5266e1461 ===== */
/* 00438c30 atcah_config_to_sign_internal */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_config_to_sign_internal(int sign_params,int config_data)

{
  int tempkey;
  undefined1 *config_ptr;
  
  if (((sign_params == 0) || (config_data == 0)) || (tempkey = *(int_u *)(sign_params + 0x10), tempkey == 0)) {
    return 0xe2;
  }
  config_ptr = (undefined1 *)(config_data + ((*(uint *)(tempkey + 0x20) >> 0x1c) + 10) * 2);
  *(ushort *)(sign_params + 4) = CONCAT11(config_ptr[1],*config_ptr);
  config_ptr = (undefined1 *)(config_data + ((*(uint *)(tempkey + 0x20) >> 0x1c) + 0x30) * 2);
  *(ushort *)(sign_params + 6) = CONCAT11(config_ptr[1],*config_ptr);
  *(undefined1 *)(sign_params + 8) = 0;
  *(undefined1 *)(sign_params + 9) = 0;
  *(byte *)(sign_params + 10) =
       (byte)((int)(uint)CONCAT11(*(undefined1 *)(config_data + 0x59),*(undefined1 *)(config_data + 0x58))
             >> (*(uint *)(tempkey + 0x20) >> 0x1c)) & 1 ^ 1;
  return 0;
}



/* ===== UNIT END 00438c30_atcah_config_to_sign_internal ===== */
/* ===== UNIT BEGIN 00438cec_atcah_sign_internal_msg BYTES=3342 SHA256=67b46c7d83b6c01dfcf548cdd45f569c2070f203872f99d9ffd9ab6772cbe13a ===== */
/* 00438cec atcah_sign_internal_msg */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_sign_internal_msg(byte *sign_msg_params)

{
  undefined4 status;
  undefined1 *num_in;
  void *tempkey;
  undefined1 hash_block [32];
  unsigned char __pad16[16]; unsigned char __frame[81];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define cmd_slot_lo (*( undefined1 * )( __frame + 4 ))
#define cmd_slot_hi (*( undefined1 * )( __frame + 5 ))
#define cmd_misc_lo (*( undefined1 * )( __frame + 6 ))
#define cmd_misc_hi (*( undefined1 * )( __frame + 7 ))
#define tempkey_flags (*( byte * )( __frame + 8 ))
#define num_in_b8 (*( undefined1 * )( __frame + 11 ))
#define num_in_b0 (*( undefined1 * )( __frame + 16 ))
#define num_in_b1 (*( undefined1 * )( __frame + 17 ))
#define num_in_b2 (*( undefined1 * )( __frame + 18 ))
#define num_in_b3 (*( undefined1 * )( __frame + 19 ))
#define is_sn_ok (*( byte * )( __frame + 20 ))
#define sign_mode (*( byte * )( __frame + 21 ))

  undefined1 sn_buf [4];

  if ((sign_msg_params == (byte *)0x0) || (tempkey = *(void **)(sign_msg_params + 0x10), tempkey == (void *)0x0)) {
    status = 0xe2;
  }
  else {
    num_in = *(undefined1 **)(sign_msg_params + 0xc);
    status = 0xe2;
    if (num_in != (undefined1 *)0x0) {
      memset(hash_block,0,0x37);
      memcpy(hash_block,tempkey,0x20);
      cmd_key_lo = (undefined1)*(undefined2 *)(sign_msg_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 2) >> 8);
      cmd_opcode = 0x41;
      cmd_slot_lo = (undefined1)*(undefined2 *)(sign_msg_params + 4);
      cmd_slot_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 4) >> 8);
      cmd_mode = *sign_msg_params;
      cmd_misc_lo = (undefined1)*(undefined2 *)(sign_msg_params + 6);
      cmd_misc_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 6) >> 8);
      tempkey_flags = (byte)(*(uint *)((int)tempkey + 0x20) >> 0x17) & 0x10 |
                 (byte)((uint)*(undefined4 *)((int)tempkey + 0x20) >> 0x1c) |
                 (byte)(*(uint *)((int)tempkey + 0x20) >> 0x15) & 0x20 |
                 (byte)(*(uint *)((int)tempkey + 0x20) >> 0x13) & 0x40 |
                 *(char *)((int)tempkey + 0x20) << 7;
      num_in_b8 = num_in[8];
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      if ((cmd_mode & 0x40) != 0) {
        memcpy(sn_buf,num_in + 4,4);
        num_in_b2 = num_in[2];
        num_in_b3 = num_in[3];
      }
      is_sn_ok = sign_msg_params[10] ^ 1;
      sign_mode = sign_msg_params[0xb];
      if (*(void **)(sign_msg_params + 0x14) != (void *)0x0) {
        memcpy(*(void **)(sign_msg_params + 0x14),hash_block,0x37);
      }
      if (*(void **)(sign_msg_params + 0x18) != (void *)0x0) {
        memcpy(*(void **)(sign_msg_params + 0x18),&cmd_mode,10);
        memcpy((void *)(*(int_u *)(sign_msg_params + 0x18) + 10),sn_buf,4);
        memcpy((void *)(*(int_u *)(sign_msg_params + 0x18) + 0xe),&num_in_b2,5);
      }
      if (*(int_u *)(sign_msg_params + 0x1c) == 0) {
        status = 0;
      }
      else {
        status = atcac_sw_sha2_256(hash_block,0x37);
      }
    }
  }
  return status;
}



/* ===== UNIT END 00438cec_atcah_sign_internal_msg ===== */
/* ===== UNIT BEGIN 00438ef0_ATSHA_i2c_send_wake_token BYTES=393 SHA256=6dc4fb3bfe3b295dcd40729cf0d9c2ceced6120e65f63861bcdd3afd4acf35ce ===== */
/* 00438ef0 ATSHA_i2c_send_wake_token */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

void ATSHA_i2c_send_wake_token(void)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
    return;
  }
  ioctl(dev_fd,0x80046b01,0);
  close(dev_fd);
  return;
}



/* ===== UNIT END 00438ef0_ATSHA_i2c_send_wake_token ===== */
/* ===== UNIT BEGIN 00438f68_ATSHA_ISendNBytes BYTES=412 SHA256=0d879b3f11adb78cb89c1b15b9f4241d67d834f557ce69d9df4e74834dd566d4 ===== */
/* 00438f68 ATSHA_ISendNBytes */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 ATSHA_ISendNBytes(void *buf,uint length)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
  }
  else {
    write(dev_fd,buf,length & 0xff);
    close(dev_fd);
  }
  return 0;
}



/* ===== UNIT END 00438f68_ATSHA_ISendNBytes ===== */
/* ===== UNIT BEGIN 00438ff4_ATSHA_IRcvNBytes BYTES=411 SHA256=1993de379d19f0dcc414a3bc36f6a04843aa39596e6f4c34ed0b3d69257813b6 ===== */
/* 00438ff4 ATSHA_IRcvNBytes */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 ATSHA_IRcvNBytes(void *buf,uint length)

{
  int dev_fd;
  
  dev_fd = open("/dev/rm_atsha204a",2);
  if (dev_fd == -1) {
    printf("file %s is opening......failure!\n","/dev/rm_atsha204a");
  }
  else {
    read(dev_fd,buf,length & 0xffff);
    close(dev_fd);
  }
  return 0;
}



/* ===== UNIT END 00438ff4_ATSHA_IRcvNBytes ===== */
/* ===== UNIT BEGIN 0043a120_atcac_sw_sha2_256_init BYTES=126 SHA256=44ae2c4484a9e5c90b06263f5734cbb39041c5ce89300139d486a354c7489cb0 ===== */
/* 0043a120 atcac_sw_sha2_256_init */

undefined4 atcac_sw_sha2_256_init(void *ctx)

{
  sw_sha256_init(ctx);
  return 0;
}



/* ===== UNIT END 0043a120_atcac_sw_sha2_256_init ===== */
/* ===== UNIT BEGIN 0043a140_atcac_sw_sha2_256_update BYTES=169 SHA256=bec7b9065923a7776ec455234a04996e6d14417f80d4d66c949c9daec963bd26 ===== */
/* 0043a140 atcac_sw_sha2_256_update */

undefined4 atcac_sw_sha2_256_update(void *ctx,void *data,uint datalen)

{
  sw_sha256_update(ctx,data,datalen);
  return 0;
}



/* ===== UNIT END 0043a140_atcac_sw_sha2_256_update ===== */
/* ===== UNIT BEGIN 0043a160_atcac_sw_sha2_256_finish BYTES=159 SHA256=5ba9dbc3577eb27becd0177a26d662f1c1bea0649c55f9df3420f74eb77b0b57 ===== */
/* 0043a160 atcac_sw_sha2_256_finish */

undefined4 atcac_sw_sha2_256_finish(void *ctx,void *digest_out)

{
  sw_sha256_final(ctx,digest_out);
  return 0;
}



/* ===== UNIT END 0043a160_atcac_sw_sha2_256_finish ===== */
/* ===== UNIT BEGIN 0043a180_atcac_sw_sha2_256 BYTES=391 SHA256=fd3e9ae2338eeafe8705d0d46e6ab5a024df8bf75eae4cda90eb148552b8e69d ===== */
/* 0043a180 atcac_sw_sha2_256 */
/* Renamed: param_1 -> data, param_2 -> datalen, param_3 -> digest_out, auStack_d0 -> sha256_ctx */

undefined4 atcac_sw_sha2_256(undefined4 data,undefined4 datalen,undefined4 digest_out)

{
  undefined1 sha256_ctx [192];
  
  sw_sha256_init(sha256_ctx);
  sw_sha256_update(sha256_ctx,data,datalen);
  sw_sha256_final(sha256_ctx,digest_out);
  return 0;
}



/* ===== UNIT END 0043a180_atcac_sw_sha2_256 ===== */
