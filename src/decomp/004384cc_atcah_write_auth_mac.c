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


