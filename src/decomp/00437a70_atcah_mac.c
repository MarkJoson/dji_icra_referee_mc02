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


