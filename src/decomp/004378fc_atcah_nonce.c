/* 004378fc atcah_nonce */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_nonce(byte *nonce_params)

{
  byte mode;
  int tempkey;
  ushort tempkey_flags;
  void *nonce_in;
  void *digest_out;
  undefined1 hash_input [32];
  undefined1 num_in [20];
  unsigned char __pad16[16]; unsigned char __frame[38];
#define nonce_cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define nonce_cmd_mode (*( byte * )( __frame + 1 ))
#define nonce_cmd_param_lo (*( undefined1 * )( __frame + 2 ))

  digest_out = *(void **)(nonce_params + 0xc);
  if ((digest_out == (void *)0x0) || (nonce_in = *(void **)(nonce_params + 4), nonce_in == (void *)0x0)) {
    return 0xe2;
  }
  mode = *nonce_params;
  if (3 < mode) {
    return 0xe2;
  }
  if (mode == 2) {
    return 0xe2;
  }
  if (mode < 2) {
    if (*(void **)(nonce_params + 8) == (void *)0x0) {
      return 0xe2;
    }
    memcpy(hash_input,*(void **)(nonce_params + 8),0x20);
    memcpy(num_in,nonce_in,0x14);
    nonce_cmd_opcode = 0x16;
    nonce_cmd_param_lo = 0;
    nonce_cmd_mode = mode;
    atcac_sw_sha2_256(hash_input,0x37,digest_out);
    tempkey = *(int_u *)(nonce_params + 0xc);
    tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xf7ff;
  }
  else {
    if (mode != 3) goto LAB_004379e8;
    memcpy(digest_out,nonce_in,0x20);
    tempkey = *(int_u *)(nonce_params + 0xc);
    tempkey_flags = *(ushort *)(tempkey + 0x20) | 0x800;
  }
  *(ushort *)(tempkey + 0x20) = tempkey_flags;
LAB_004379e8:
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfff;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfbff
  ;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) & 0xfeff
  ;
  *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) = *(ushort *)(*(int_u *)(nonce_params + 0xc) + 0x20) | 0x80;
  return 0;
}


