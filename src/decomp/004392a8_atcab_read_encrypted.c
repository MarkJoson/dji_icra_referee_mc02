/* 004392a8 atcab_read_encrypted */

int atcab_read_encrypted(ushort param_1,void *param_2,byte param_3,int param_4)

{
  int iVar1;
  undefined1 auStack_172 [32];
  undefined1 auStack_152 [102];
  undefined1 auStack_ec [36];
  undefined1 auStack_c8 [32];
  undefined1 auStack_a8 [32];
  undefined1 auStack_88 [4];
  undefined1 auStack_84 [4];
  undefined1 auStack_80 [24];
  unsigned char __pad16[16]; unsigned char __frame[5462];
#define local_68 (*( undefined2 * )( __frame + 0 ))
#define local_64 (*( undefined4 * )( __frame + 4 ))
#define local_5c (*( int_u * )( __frame + 12 ))
#define local_50 (*( undefined4 * )( __frame + 24 ))
#define local_4c (*( undefined4 * )( __frame + 28 ))
#define local_48 (*( undefined4 * )( __frame + 32 ))
#define local_44 (*( undefined4 * )( __frame + 36 ))
#define local_40 (*( undefined4 * )( __frame + 40 ))
#define local_3c (*( undefined4 * )( __frame + 44 ))
#define local_24 (*( undefined4 * )( __frame + 68 ))
  ushort uStack_66;

  undefined1 *local_60;

  undefined4 *local_58;
  undefined1 *local_54;

  undefined4 *local_38;
  undefined1 *local_34;
  undefined1 *local_30;
  undefined1 *local_2c;
  undefined1 *local_28;

  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  local_40 = 0;
  memset(auStack_a8,0,0x20);
  memset(auStack_c8,0,0x20);
  local_24 = 0;
  if (0xf < param_1) {
    return 0xe2;
  }
  if (param_2 == (void *)0x0) {
    return 0xe2;
  }
  if (param_4 == 0) {
    memcpy(auStack_172,param_2,0x20);
    memset(auStack_152,0,0x20);
  }
  else {
    iVar1 = atcab_read_zone(0,0,0,0,auStack_88,0x20);
    if (iVar1 != 0) {
      return iVar1;
    }
    memmove(auStack_84,auStack_80,5);
    iVar1 = atcab_nonce_rand(&local_50,auStack_a8);
    if (iVar1 != 0) {
      return iVar1;
    }
    memset(auStack_ec,0,0x24);
    local_30 = auStack_ec;
    local_3c = 0;
    local_38 = &local_50;
    local_34 = auStack_a8;
    iVar1 = atcah_nonce(&local_3c);
    local_58 = &local_24;
    if (iVar1 != 0) {
      return iVar1;
    }
    local_24 = CONCAT22(0x1502,(ushort)param_3 << 8);
    iVar1 = atcab_gendig(2,param_3,local_58,4);
    if (iVar1 != 0) {
      return iVar1;
    }
    local_60 = auStack_88;
    local_54 = auStack_ec;
    local_64 = 0;
    _local_68 = CONCAT22(0x200,(ushort)param_3);
    local_5c = param_4;
    iVar1 = atcah_gen_dig(&local_68);
    if (iVar1 != 0) {
      return iVar1;
    }
  }
  iVar1 = atcab_read_bytes_zone(2,param_1,0,auStack_c8,0x20);
  if (iVar1 == 0) {
    local_28 = auStack_ec;
    local_2c = auStack_c8;
    iVar1 = atcah_decrypt(&local_2c);
    if (iVar1 == 0) {
      memcpy(param_2,auStack_c8,0x20);
      iVar1 = 0;
    }
  }
  return iVar1;
}


