/* 004392a8 atcab_read_encrypted */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */
#define k_atca_gendig_tempkey_id 0x1502 /* GenDig key id selecting TempKey as data source */

int atcab_read_encrypted(ushort key_id,void *data_out,byte enc_key_id,int enc_key)

{
  int status;
  undefined1 data_copy [32];
  undefined1 pad_buf [102];
  undefined1 nonce_digest [36];
  undefined1 read_data [32];
  undefined1 num_in_buf [32];
  undefined1 tempkey_data [4];
  undefined1 tempkey_data4 [4];
  undefined1 tempkey_data8 [24];
  unsigned char __pad16[16]; unsigned char __frame[5462];
#define gen_dig_params (*( undefined2 * )( __frame + 0 ))
#define gen_dig_mode (*( undefined4 * )( __frame + 4 ))
#define gen_dig_enc_key (*( int_u * )( __frame + 12 ))
#define nonce_buf0 (*( undefined4 * )( __frame + 24 ))
#define nonce_buf1 (*( undefined4 * )( __frame + 28 ))
#define nonce_buf2 (*( undefined4 * )( __frame + 32 ))
#define nonce_buf3 (*( undefined4 * )( __frame + 36 ))
#define nonce_buf4 (*( undefined4 * )( __frame + 40 ))
#define nonce_mode (*( undefined4 * )( __frame + 44 ))
#define gen_dig_key_id (*( undefined4 * )( __frame + 68 ))
  ushort unused_stack_66;

  undefined1 *gen_dig_num_in;

  undefined4 *gen_dig_other_ptr;
  undefined1 *gen_dig_tempkey;

  undefined4 *nonce_in_ptr;
  undefined1 *num_in_ptr;
  undefined1 *nonce_digest_ptr;
  undefined1 *decrypt_data_ptr;
  undefined1 *decrypt_tempkey_ptr;

  nonce_buf0 = 0;
  nonce_buf1 = 0;
  nonce_buf2 = 0;
  nonce_buf3 = 0;
  nonce_buf4 = 0;
  memset(num_in_buf,0,0x20);
  memset(read_data,0,0x20);
  gen_dig_key_id = 0;
  if (0xf < key_id) {
    return 0xe2;
  }
  if (data_out == (void *)0x0) {
    return 0xe2;
  }
  if (enc_key == 0) {
    memcpy(data_copy,data_out,0x20);
    memset(pad_buf,0,0x20);
  }
  else {
    status = atcab_read_zone(0,0,0,0,tempkey_data,0x20);
    if (status != 0) {
      return status;
    }
    memmove(tempkey_data4,tempkey_data8,5);
    status = atcab_nonce_rand(&nonce_buf0,num_in_buf);
    if (status != 0) {
      return status;
    }
    memset(nonce_digest,0,0x24);
    nonce_digest_ptr = nonce_digest;
    nonce_mode = 0;
    nonce_in_ptr = &nonce_buf0;
    num_in_ptr = num_in_buf;
    status = atcah_nonce(&nonce_mode);
    gen_dig_other_ptr = &gen_dig_key_id;
    if (status != 0) {
      return status;
    }
    gen_dig_key_id = CONCAT22(k_atca_gendig_tempkey_id,(ushort)enc_key_id << 8);
    status = atcab_gendig(2,enc_key_id,gen_dig_other_ptr,4);
    if (status != 0) {
      return status;
    }
    gen_dig_num_in = tempkey_data;
    gen_dig_tempkey = nonce_digest;
    gen_dig_mode = 0;
    _local_68 = CONCAT22(0x200,(ushort)enc_key_id);
    gen_dig_enc_key = enc_key;
    status = atcah_gen_dig(&gen_dig_params);
    if (status != 0) {
      return status;
    }
  }
  status = atcab_read_bytes_zone(2,key_id,0,read_data,0x20);
  if (status == 0) {
    decrypt_tempkey_ptr = nonce_digest;
    decrypt_data_ptr = read_data;
    status = atcah_decrypt(&decrypt_data_ptr);
    if (status == 0) {
      memcpy(data_out,read_data,0x20);
      status = 0;
    }
  }
  return status;
}


