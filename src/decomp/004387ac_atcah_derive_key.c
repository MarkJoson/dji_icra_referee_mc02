/* 004387ac atcah_derive_key */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_derive_key(byte *derive_params)

{
  byte mode;
  ushort key_id;
  undefined4 status;
  undefined1 *num_in;
  void *tempkey;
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

  undefined1 pad_zero [25];
  undefined1 tempkey_digest [32];
  
  if (*(void **)(derive_params + 8) == (void *)0x0) {
    status = 0xe2;
  }
  else {
    digest_out = *(int_u *)(derive_params + 0xc);
    status = 0xe2;
    if ((((digest_out != 0) && (tempkey = *(void **)(derive_params + 0x10), tempkey != (void *)0x0)) &&
        (mode = *derive_params, (mode & 0xfb) == 0)) && (key_id = *(ushort *)(derive_params + 2), key_id < 0x10)
       ) {
      if (((*(uint *)((int)tempkey + 0x20) & 0x1800000) == 0x800000) &&
         (((*(uint *)((int)tempkey + 0x20) >> 0x1b ^ (uint)(mode >> 2)) & 1) == 0)) {
        memcpy(input_block,*(void **)(derive_params + 8),0x20);
        cmd_opcode = 0x1c;
        num_in = *(undefined1 **)(derive_params + 4);
        cmd_key_lo = (undefined1)key_id;
        cmd_key_hi = 0;
        num_in_b8 = num_in[8];
        num_in_b0 = *num_in;
        num_in_b1 = num_in[1];
        cmd_mode = mode;
        memset(pad_zero,0,0x19);
        memcpy(tempkey_digest,tempkey,0x20);
        atcac_sw_sha2_256(input_block,0x60,digest_out);
        *(ushort *)(*(int_u *)(derive_params + 0x10) + 0x20) =
             *(ushort *)(*(int_u *)(derive_params + 0x10) + 0x20) & 0xff7f;
        status = 0;
      }
      else {
        *(ushort *)((int)tempkey + 0x20) = *(ushort *)((int)tempkey + 0x20) & 0xff7f;
        status = 0xf4;
      }
    }
  }
  return status;
}


