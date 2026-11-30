/* 00435608 atcab_read_enc */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */
#define k_atca_read_zone_data 0x82 /* read-data command flag with 32-byte high bit */

int atcab_read_enc(undefined2 key_id,undefined1 block,int data,int enc_key,ushort enc_key_id)

{
  int byte_idx;
  byte *data_byte_ptr;
  byte *digest_byte_ptr;
  int status;
  unsigned char __pad16[16]; unsigned char __frame[5554];
#define tempkey_digest (*( byte (*)[36] )( __frame + 0 ))
#define gen_dig_params (*( undefined1 * )( __frame + 100 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 104 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 112 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 124 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 128 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 132 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 136 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 140 ))
#define nonce_mode (*( undefined4 * )( __frame + 144 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 160 ))
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];

  uint3 unused_stack_6b;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  byte *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  byte *nonce_digest_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  status = 0xe2;
  gen_dig_key_id = 0;
  if ((data != 0) && (enc_key != 0)) {
    status = atcab_read_data(0,0,0,0,tempkey_data,0x20);
    if (status == 0) {
      memmove(tempkey_data4,tempkey_data8,5);
      status = atcab_challenge_seed_update(&nonce_buf0,num_in_buf);
      if (status == 0) {
        memset(tempkey_digest,0,0x24);
        nonce_digest_ptr = tempkey_digest;
        nonce_mode = 0;
        nonce_in_ptr = &nonce_buf0;
        num_in_ptr = num_in_buf;
        status = atcah_nonce(&nonce_mode);
        if (status == 0) {
          gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,enc_key_id << 8);
          gen_dig_key_id = CONCAT31(gen_dig_key_id._0_3_,(char)(enc_key_id >> 8));
          status = atcab_gendig(2,enc_key_id,&gen_dig_key_id,4);
          if (status == 0) {
            gen_dig_num_in = tempkey_data;
            gen_dig_tempkey = tempkey_digest;
            gen_dig_mode = 0;
            _local_6c = CONCAT13(2,(uint3)enc_key_id);
            gen_dig_enc_key = enc_key;
            gen_dig_other_ptr = &gen_dig_key_id;
            status = atcah_gen_dig(&gen_dig_params);
            if (status == 0) {
              status = atcab_read_zone(k_atca_read_zone_data,key_id,block,0,data,0x20);
              if (status == 0) {
                byte_idx = 0;
                do {
                  data_byte_ptr = (byte *)(data + byte_idx);
                  digest_byte_ptr = tempkey_digest + byte_idx;
                  byte_idx = byte_idx + 1;
                  *data_byte_ptr = *digest_byte_ptr ^ *data_byte_ptr;
                } while (byte_idx != 0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return status;
}


