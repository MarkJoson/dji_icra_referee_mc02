/* 00438330 atcah_gen_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_gen_mac(char *gen_mac_params)

{
  undefined4 status;
  undefined1 *num_in;
  int tempkey_ptr;
  ushort tempkey_flags;
  void *tempkey;
  void *key_digest;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[34];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( char * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 key_digest_buf [32];
  
  key_digest = *(void **)(gen_mac_params + 0xc);
  if ((key_digest == (void *)0x0) || (tempkey = *(void **)(gen_mac_params + 0x14), tempkey == (void *)0x0)) {
    status = 0xe2;
  }
  else if ((*(uint *)((int)tempkey + 0x20) & 0x1800000) == 0x800000) {
    memcpy(tempkey_digest_buf,tempkey,0x20);
    cmd_opcode = 0x12;
    cmd_mode = *gen_mac_params;
    cmd_key_lo = (undefined1)*(undefined2 *)(gen_mac_params + 2);
    cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(gen_mac_params + 2) >> 8);
    num_in = *(undefined1 **)(gen_mac_params + 8);
    num_in_b8 = num_in[8];
    num_in_b0 = *num_in;
    num_in_b1 = num_in[1];
    memset(pad_zero,0,0x19);
    memcpy(key_digest_buf,key_digest,0x20);
    atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey);
    *(ushort *)(*(int_u *)(gen_mac_params + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(gen_mac_params + 0x14) + 0x20) | 0x80;
    tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
    if ((*gen_mac_params == '\x02') && (*(ushort *)(gen_mac_params + 2) < 0x10)) {
      *(ushort *)(tempkey_ptr + 0x20) = *(ushort *)(tempkey_ptr + 0x20) | 0x400;
      tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey_ptr + 0x20) & 0xfff | (ushort)(byte)gen_mac_params[3] << 0xc;
    }
    else {
      *(ushort *)(tempkey_ptr + 0x20) = *(ushort *)(tempkey_ptr + 0x20) & 0xfbff;
      tempkey_ptr = *(int_u *)(gen_mac_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey_ptr + 0x20) & 0xfff;
    }
    *(ushort *)(tempkey_ptr + 0x20) = tempkey_flags;
    status = 0;
  }
  else {
    *(ushort *)((int)tempkey + 0x20) = *(ushort *)((int)tempkey + 0x20) & 0xff7f;
    status = 0xf4;
  }
  return status;
}


