/* 004380f0 atcah_gen_dig */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_gen_dig(byte *gen_dig_params)

{
  byte mode;
  int tempkey;
  undefined4 status;
  ushort tempkey_flags;
  void *tempkey_digest;
  undefined1 *num_in;
  void *tempkey_out;
  undefined1 tempkey_digest_buf [32];
  unsigned char __pad16[16]; unsigned char __frame[37];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define num_in_b8 (*( undefined1 * )( __frame + 4 ))
#define num_in_b0 (*( undefined1 * )( __frame + 5 ))
#define num_in_b1 (*( undefined1 * )( __frame + 6 ))

  undefined1 pad_zero [25];
  undefined1 key_digest_buf [36];
  
  num_in = *(undefined1 **)(gen_dig_params + 8);
  if ((num_in == (undefined1 *)0x0) || (tempkey_out = *(void **)(gen_dig_params + 0x14), tempkey_out == (void *)0x0))
  {
LAB_00438310:
    status = 0xe2;
  }
  else {
    mode = *gen_dig_params;
    if (mode == 3) {
LAB_00438160:
      if (*(void **)(gen_dig_params + 0x10) == (void *)0x0) goto LAB_00438310;
      if (5 < mode) {
        return 0xe2;
      }
      if ((mode != 3) || (-1 < *(short_u *)(gen_dig_params + 2))) goto LAB_004381ac;
      memcpy(tempkey_digest_buf,*(void **)(gen_dig_params + 0x10),0x20);
LAB_004381f0:
      cmd_opcode = 0x15;
      cmd_key_lo = (undefined1)*(undefined2 *)(gen_dig_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(gen_dig_params + 2) >> 8);
      cmd_mode = mode;
    }
    else {
      if (*(int_u *)(gen_dig_params + 0xc) == 0) goto LAB_00438310;
      if (mode == 2) {
        if (gen_dig_params[4] != 0) goto LAB_00438160;
      }
      else if (5 < mode) {
        return 0xe2;
      }
LAB_004381ac:
      memcpy(tempkey_digest_buf,*(void **)(gen_dig_params + 0xc),0x20);
      if ((mode != 2) || (gen_dig_params[4] == 0)) goto LAB_004381f0;
      memcpy(&cmd_opcode,*(void **)(gen_dig_params + 0x10),4);
    }
    num_in_b8 = num_in[8];
    num_in_b0 = *num_in;
    num_in_b1 = num_in[1];
    memset(pad_zero,0,0x19);
    if ((mode == 3) && (-1 < *(short_u *)(gen_dig_params + 2))) {
      tempkey_digest = *(void **)(gen_dig_params + 0x10);
    }
    else {
      tempkey_digest = tempkey_out;
    }
    memcpy(key_digest_buf,tempkey_digest,0x20);
    atcac_sw_sha2_256(tempkey_digest_buf,0x60,tempkey_out);
    *(ushort *)(*(int_u *)(gen_dig_params + 0x14) + 0x20) =
         *(ushort *)(*(int_u *)(gen_dig_params + 0x14) + 0x20) | 0x80;
    tempkey = *(int_u *)(gen_dig_params + 0x14);
    if ((*gen_dig_params == 2) && (*(ushort *)(gen_dig_params + 2) < 0x10)) {
      *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) | 0x400;
      tempkey = *(int_u *)(gen_dig_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xfff | (ushort)gen_dig_params[3] << 0xc;
    }
    else {
      *(ushort *)(tempkey + 0x20) = *(ushort *)(tempkey + 0x20) & 0xfbff;
      tempkey = *(int_u *)(gen_dig_params + 0x14);
      tempkey_flags = *(ushort *)(tempkey + 0x20) & 0xfff;
    }
    *(ushort *)(tempkey + 0x20) = tempkey_flags;
    status = 0;
  }
  return status;
}


