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


