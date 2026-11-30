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


