/* 00438910 atcah_derive_key_mac */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_derive_key_mac(byte *derive_key_mac_params)

{
  byte mode;
  ushort key_id;
  undefined4 status;
  undefined1 *num_in;
  int digest_out;
  undefined1 input_block [32];
  unsigned char __pad16[16]; unsigned char __frame[44];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  if ((*(void **)(derive_key_mac_params + 8) == (void *)0x0) || (digest_out = *(int_u *)(derive_key_mac_params + 0xc), digest_out == 0)) {
    status = 0xe2;
  }
  else {
    mode = *derive_key_mac_params;
    status = 0xe2;
    if ((mode & 0xfb) == 0) {
      key_id = *(ushort *)(derive_key_mac_params + 2);
      if (key_id < 0x10) {
        memcpy(input_block,*(void **)(derive_key_mac_params + 8),0x20);
        cmd_opcode = 0x1c;
        num_in = *(undefined1 **)(derive_key_mac_params + 4);
        cmd_key_lo = (undefined1)key_id;
        cmd_key_hi = 0;
        num_in_b8 = num_in[8];
        num_in_b0 = *num_in;
        num_in_b1 = num_in[1];
        cmd_mode = mode;
        atcac_sw_sha2_256(input_block,0x27,digest_out);
        status = 0;
      }
    }
  }
  return status;
}


