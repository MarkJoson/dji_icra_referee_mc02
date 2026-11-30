/* 00435bf4 atcab_priv_write */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */

int atcab_priv_write(ushort key_id,void *priv_key,byte write_key_id,int write_key)

{
  int status;
  undefined4 exec_time_ms;
  undefined1 cmd_packet;
  unsigned char __pad16[16]; unsigned char __frame[5785];
#define cmd_count (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( undefined1 * )( __frame + 2 ))
#define cmd_param1 (*( ushort * )( __frame + 3 ))
#define rsp_size (*( ushort * )( __frame + 137 ))
#define auth_params_mode (*( undefined1 (*)[2] )( __frame + 307 ))
#define auth_params_key_id (*( ushort * )( __frame + 309 ))
#define gen_dig_params (*( undefined2 * )( __frame + 331 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 335 ))
#define gen_dig_key (*( int_u * )( __frame + 343 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 355 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 359 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 363 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 367 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 371 ))
#define nonce_mode (*( undefined4 * )( __frame + 375 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 391 ))

  undefined1 priv_cmd_data [36];
  undefined1 priv_cmd_mac [96];

  undefined1 enc_priv_key [36];
  undefined1 tempkey_digest [36];
  undefined1 mac_buf [32];
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];

  undefined1 *auth_params_num_in;
  void *auth_params_data;
  undefined1 *auth_params_enc_data;
  undefined1 *auth_params_mac;
  undefined1 *auth_params_tempkey;

  ushort unused_stack_6a;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  undefined1 *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  undefined1 *nonce_digest_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  memset(enc_priv_key,0,0x24);
  memset(mac_buf,0,0x20);
  gen_dig_key_id = 0;
  if (0xf < key_id) {
    return 0xe2;
  }
  if (priv_key == (void *)0x0) {
    return 0xe2;
  }
  if (write_key == 0) {
    cmd_mode = 0;
    cmd_param1 = key_id;
    memcpy(priv_cmd_data,priv_key,0x24);
    memset(priv_cmd_mac,0,0x20);
  }
  else {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status != 0) goto LAB_00435ea4;
    memmove(tempkey_data4,tempkey_data8,5);
    status = atcab_challenge_seed_update(&nonce_buf0,num_in_buf);
    if (status != 0) goto LAB_00435ea4;
    memset(tempkey_digest,0,0x24);
    nonce_digest_ptr = tempkey_digest;
    nonce_mode = 0;
    nonce_in_ptr = &nonce_buf0;
    num_in_ptr = num_in_buf;
    status = atcah_nonce(&nonce_mode);
    if (status != 0) goto LAB_00435ea4;
    gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,(ushort)write_key_id << 8);
    status = atcab_gendig(2,write_key_id,&gen_dig_key_id,4);
    if (status != 0) goto LAB_00435ea4;
    gen_dig_num_in = tempkey_data;
    gen_dig_tempkey = tempkey_digest;
    gen_dig_mode = 0;
    _local_6c = CONCAT22(0x200,(ushort)write_key_id);
    gen_dig_key = write_key;
    gen_dig_other_ptr = &gen_dig_key_id;
    status = atcah_gen_dig(&gen_dig_params);
    if (status != 0) goto LAB_00435ea4;
    auth_params_num_in = tempkey_data;
    auth_params_tempkey = tempkey_digest;
    auth_params_mode[0] = 0x40;
    auth_params_key_id = key_id;
    auth_params_data = priv_key;
    auth_params_enc_data = enc_priv_key;
    auth_params_mac = mac_buf;
    status = atcah_privwrite_auth_mac(auth_params_mode);
    if (status != 0) goto LAB_00435ea4;
    cmd_mode = 0x40;
    cmd_param1 = key_id;
    memcpy(priv_cmd_data,enc_priv_key,0x24);
    memcpy(priv_cmd_mac,mac_buf,0x20);
  }
  status = atPrivWrite(&cmd_packet);
  if (status == 0) {
    exec_time_ms = atGetExecTime(0xd);
    status = atwake();
    if ((status == 0) && (status = atsend(&cmd_packet,cmd_count), status == 0)) {
      atca_delay_ms(exec_time_ms);
      status = atreceive(priv_cmd_data,rsp_size);
      if (status == 0) {
        if (rsp_size < 4) {
          status = (rsp_size == 0) + 0xe6;
        }
        else {
          status = isATCAError(priv_cmd_data);
        }
      }
    }
  }
LAB_00435ea4:
  atidle();
  return status;
}


