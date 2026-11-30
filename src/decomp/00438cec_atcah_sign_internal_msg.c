/* 00438cec atcah_sign_internal_msg */
/* Wave 2 A6: renamed Ghidra stack temporaries/parameters to semantic ATCA roles. */

undefined4 atcah_sign_internal_msg(byte *sign_msg_params)

{
  undefined4 status;
  undefined1 *num_in;
  void *tempkey;
  undefined1 hash_block [32];
  unsigned char __pad16[16]; unsigned char __frame[81];
#define cmd_opcode (*( undefined1 * )( __frame + 0 ))
#define cmd_mode (*( byte * )( __frame + 1 ))
#define cmd_key_lo (*( undefined1 * )( __frame + 2 ))
#define cmd_key_hi (*( undefined1 * )( __frame + 3 ))
#define cmd_slot_lo (*( undefined1 * )( __frame + 4 ))
#define cmd_slot_hi (*( undefined1 * )( __frame + 5 ))
#define cmd_misc_lo (*( undefined1 * )( __frame + 6 ))
#define cmd_misc_hi (*( undefined1 * )( __frame + 7 ))
#define tempkey_flags (*( byte * )( __frame + 8 ))
#define num_in_b8 (*( undefined1 * )( __frame + 11 ))
#define num_in_b0 (*( undefined1 * )( __frame + 16 ))
#define num_in_b1 (*( undefined1 * )( __frame + 17 ))
#define num_in_b2 (*( undefined1 * )( __frame + 18 ))
#define num_in_b3 (*( undefined1 * )( __frame + 19 ))
#define is_sn_ok (*( byte * )( __frame + 20 ))
#define sign_mode (*( byte * )( __frame + 21 ))

  undefined1 sn_buf [4];

  if ((sign_msg_params == (byte *)0x0) || (tempkey = *(void **)(sign_msg_params + 0x10), tempkey == (void *)0x0)) {
    status = 0xe2;
  }
  else {
    num_in = *(undefined1 **)(sign_msg_params + 0xc);
    status = 0xe2;
    if (num_in != (undefined1 *)0x0) {
      memset(hash_block,0,0x37);
      memcpy(hash_block,tempkey,0x20);
      cmd_key_lo = (undefined1)*(undefined2 *)(sign_msg_params + 2);
      cmd_key_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 2) >> 8);
      cmd_opcode = 0x41;
      cmd_slot_lo = (undefined1)*(undefined2 *)(sign_msg_params + 4);
      cmd_slot_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 4) >> 8);
      cmd_mode = *sign_msg_params;
      cmd_misc_lo = (undefined1)*(undefined2 *)(sign_msg_params + 6);
      cmd_misc_hi = (undefined1)((ushort)*(undefined2 *)(sign_msg_params + 6) >> 8);
      tempkey_flags = (byte)(*(uint *)((int)tempkey + 0x20) >> 0x17) & 0x10 |
                 (byte)((uint)*(undefined4 *)((int)tempkey + 0x20) >> 0x1c) |
                 (byte)(*(uint *)((int)tempkey + 0x20) >> 0x15) & 0x20 |
                 (byte)(*(uint *)((int)tempkey + 0x20) >> 0x13) & 0x40 |
                 *(char *)((int)tempkey + 0x20) << 7;
      num_in_b8 = num_in[8];
      num_in_b0 = *num_in;
      num_in_b1 = num_in[1];
      if ((cmd_mode & 0x40) != 0) {
        memcpy(sn_buf,num_in + 4,4);
        num_in_b2 = num_in[2];
        num_in_b3 = num_in[3];
      }
      is_sn_ok = sign_msg_params[10] ^ 1;
      sign_mode = sign_msg_params[0xb];
      if (*(void **)(sign_msg_params + 0x14) != (void *)0x0) {
        memcpy(*(void **)(sign_msg_params + 0x14),hash_block,0x37);
      }
      if (*(void **)(sign_msg_params + 0x18) != (void *)0x0) {
        memcpy(*(void **)(sign_msg_params + 0x18),&cmd_mode,10);
        memcpy((void *)(*(int_u *)(sign_msg_params + 0x18) + 10),sn_buf,4);
        memcpy((void *)(*(int_u *)(sign_msg_params + 0x18) + 0xe),&num_in_b2,5);
      }
      if (*(int_u *)(sign_msg_params + 0x1c) == 0) {
        status = 0;
      }
      else {
        status = atcac_sw_sha2_256(hash_block,0x37);
      }
    }
  }
  return status;
}


