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


