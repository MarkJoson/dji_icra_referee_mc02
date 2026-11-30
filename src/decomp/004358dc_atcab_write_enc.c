/* 004358dc atcab_write_enc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */
#define k_atca_write_zone_data 0x82 /* write-data command flag for a 32-byte zone write */

int atcab_write_enc(undefined2 key_id,undefined1 block,int data,int enc_key,ushort enc_key_id)

{
  int status;
  undefined1 tempkey_digest [36];
  undefined1 write_mac [32];
  undefined1 write_data [32];
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];
  unsigned char __pad16[16]; unsigned char __frame[5478];
#define auth_params_mode (*( undefined1 (*)[2] )( __frame + 0 ))
#define auth_params_key_id (*( undefined2 * )( __frame + 2 ))
#define auth_mac_data_ptr (*( int_u * )( __frame + 8 ))
#define gen_dig_params (*( undefined1 * )( __frame + 24 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 28 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 36 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 48 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 52 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 56 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 60 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 64 ))
#define nonce_mode (*( undefined4 * )( __frame + 68 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 84 ))
#define word_addr (*( undefined2 (*)[2] )( __frame + 88 ))

  undefined1 *auth_params_num_in;

  undefined1 *auth_params_data;
  undefined1 *auth_params_mac;
  undefined1 *auth_params_tempkey;

  uint3 unused_stack_6b;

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
  memset(write_data,0,0x20);
  memset(write_mac,0,0x20);
  gen_dig_key_id = 0;
  status = 0xe2;
  if ((data != 0) && (enc_key != 0)) {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status == 0) {
      memmove(tempkey_data4,tempkey_data8,5);
      memset(tempkey_digest,0,0x24);
      nonce_in_ptr = &nonce_buf0;
      nonce_digest_ptr = tempkey_digest;
      nonce_mode = 0;
      num_in_ptr = num_in_buf;
      status = atcab_challenge_seed_update(nonce_in_ptr,num_in_buf);
      if (status == 0) {
        status = atcah_nonce(&nonce_mode);
        gen_dig_other_ptr = &gen_dig_key_id;
        if (status == 0) {
          gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,enc_key_id << 8);
          gen_dig_key_id = CONCAT31(gen_dig_key_id._0_3_,(char)(enc_key_id >> 8));
          status = atcab_gendig(2,enc_key_id,gen_dig_other_ptr,4);
          if (status == 0) {
            gen_dig_num_in = tempkey_data;
            gen_dig_tempkey = tempkey_digest;
            gen_dig_mode = 0;
            _local_6c = CONCAT13(2,(uint3)enc_key_id);
            gen_dig_enc_key = enc_key;
            status = atcah_gen_dig(&gen_dig_params);
            if (status == 0) {
              status = atcab_get_addr(2,key_id,block,0,word_addr);
              if (status == 0) {
                auth_params_mode[0] = k_atca_write_zone_data;
                auth_params_key_id = word_addr[0];
                auth_params_num_in = tempkey_data;
                auth_params_tempkey = tempkey_digest;
                auth_mac_data_ptr = data;
                auth_params_data = write_data;
                auth_params_mac = write_mac;
                status = atcah_write_auth_mac(auth_params_mode);
                if (status == 0) {
                  status = atcab_write(auth_params_mode[0],auth_params_key_id,auth_params_data,auth_params_mac);
                }
              }
            }
          }
        }
      }
    }
  }
  return status;
}


