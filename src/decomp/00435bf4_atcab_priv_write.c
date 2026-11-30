/* 00435bf4 atcab_priv_write */

int atcab_priv_write(ushort param_1,void *param_2,byte param_3,int param_4)

{
  int iVar1;
  undefined4 uVar2;
  undefined1 uStack_1b8;
  unsigned char __pad16[16]; unsigned char __frame[5785];
#define local_1b7 (*( undefined1 * )( __frame + 0 ))
#define local_1b5 (*( undefined1 * )( __frame + 2 ))
#define local_1b4 (*( ushort * )( __frame + 3 ))
#define local_12e (*( ushort * )( __frame + 137 ))
#define local_84 (*( undefined1 (*)[2] )( __frame + 307 ))
#define local_82 (*( ushort * )( __frame + 309 ))
#define local_6c (*( undefined2 * )( __frame + 331 ))
#define local_68 (*( undefined4 * )( __frame + 335 ))
#define local_60 (*( int_u * )( __frame + 343 ))
#define local_54 (*( undefined4 * )( __frame + 355 ))
#define local_50 (*( undefined4 * )( __frame + 359 ))
#define local_4c (*( undefined4 * )( __frame + 363 ))
#define local_48 (*( undefined4 * )( __frame + 367 ))
#define local_44 (*( undefined4 * )( __frame + 371 ))
#define local_40 (*( undefined4 * )( __frame + 375 ))
#define local_30 (*( undefined4 * )( __frame + 391 ))

  undefined1 auStack_1b2 [36];
  undefined1 auStack_18e [96];

  undefined1 auStack_12c [36];
  undefined1 auStack_108 [36];
  undefined1 auStack_e4 [32];
  undefined1 auStack_c4 [32];
  undefined1 auStack_a4 [4];
  undefined1 auStack_a0 [4];
  undefined1 auStack_9c [24];

  undefined1 *local_80;
  void *local_7c;
  undefined1 *local_78;
  undefined1 *local_74;
  undefined1 *local_70;

  ushort uStack_6a;

  undefined1 *local_64;

  undefined4 *local_5c;
  undefined1 *local_58;

  undefined4 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;

  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  memset(auStack_c4,0,0x20);
  memset(auStack_12c,0,0x24);
  memset(auStack_e4,0,0x20);
  local_30 = 0;
  if (0xf < param_1) {
    return 0xe2;
  }
  if (param_2 == (void *)0x0) {
    return 0xe2;
  }
  if (param_4 == 0) {
    local_1b5 = 0;
    local_1b4 = param_1;
    memcpy(auStack_1b2,param_2,0x24);
    memset(auStack_18e,0,0x20);
  }
  else {
    iVar1 = FUN_00434d24(0,0,0,0,auStack_a4,0x20);
    if (iVar1 != 0) goto LAB_00435ea4;
    memmove(auStack_a0,auStack_9c,5);
    iVar1 = atcab_challenge_seed_update(&local_54,auStack_c4);
    if (iVar1 != 0) goto LAB_00435ea4;
    memset(auStack_108,0,0x24);
    local_34 = auStack_108;
    local_40 = 0;
    local_3c = &local_54;
    local_38 = auStack_c4;
    iVar1 = atcah_nonce(&local_40);
    if (iVar1 != 0) goto LAB_00435ea4;
    local_30 = CONCAT22(0x1502,(ushort)param_3 << 8);
    iVar1 = atcab_gendig(2,param_3,&local_30,4);
    if (iVar1 != 0) goto LAB_00435ea4;
    local_64 = auStack_a4;
    local_58 = auStack_108;
    local_68 = 0;
    _local_6c = CONCAT22(0x200,(ushort)param_3);
    local_60 = param_4;
    local_5c = &local_30;
    iVar1 = atcah_gen_dig(&local_6c);
    if (iVar1 != 0) goto LAB_00435ea4;
    local_80 = auStack_a4;
    local_70 = auStack_108;
    local_84[0] = 0x40;
    local_82 = param_1;
    local_7c = param_2;
    local_78 = auStack_12c;
    local_74 = auStack_e4;
    iVar1 = atcah_privwrite_auth_mac(local_84);
    if (iVar1 != 0) goto LAB_00435ea4;
    local_1b5 = 0x40;
    local_1b4 = param_1;
    memcpy(auStack_1b2,auStack_12c,0x24);
    memcpy(auStack_18e,auStack_e4,0x20);
  }
  iVar1 = atPrivWrite(&uStack_1b8);
  if (iVar1 == 0) {
    uVar2 = atGetExecTime(0xd);
    iVar1 = atwake();
    if ((iVar1 == 0) && (iVar1 = atsend(&uStack_1b8,local_1b7), iVar1 == 0)) {
      atca_delay_ms(uVar2);
      iVar1 = atreceive(auStack_1b2,local_12e);
      if (iVar1 == 0) {
        if (local_12e < 4) {
          iVar1 = (local_12e == 0) + 0xe6;
        }
        else {
          iVar1 = isATCAError(auStack_1b2);
        }
      }
    }
  }
LAB_00435ea4:
  atidle();
  return iVar1;
}


