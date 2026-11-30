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


