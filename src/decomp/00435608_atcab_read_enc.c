/* 00435608 atcab_read_enc */

int atcab_read_enc(undefined2 param_1,undefined1 param_2,int param_3,int param_4,ushort param_5)

{
  int iVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  unsigned char __pad16[16]; unsigned char __frame[5554];
#define local_d0 (*( byte (*)[36] )( __frame + 0 ))
#define local_6c (*( undefined1 * )( __frame + 100 ))
#define local_68 (*( undefined4 * )( __frame + 104 ))
#define local_60 (*( int_u * )( __frame + 112 ))
#define local_54 (*( undefined4 * )( __frame + 124 ))
#define local_50 (*( undefined4 * )( __frame + 128 ))
#define local_4c (*( undefined4 * )( __frame + 132 ))
#define local_48 (*( undefined4 * )( __frame + 136 ))
#define local_44 (*( undefined4 * )( __frame + 140 ))
#define local_40 (*( undefined4 * )( __frame + 144 ))
#define local_30 (*( undefined4 * )( __frame + 160 ))
  undefined1 auStack_ac [32];
  undefined1 auStack_8c [4];
  undefined1 auStack_88 [4];
  undefined1 auStack_84 [24];

  uint3 uStack_6b;

  undefined1 *local_64;

  undefined4 *local_5c;
  byte *local_58;

  undefined4 *local_3c;
  undefined1 *local_38;
  byte *local_34;

  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  memset(auStack_ac,0,0x20);
  iVar4 = 0xe2;
  local_30 = 0;
  if ((param_3 != 0) && (param_4 != 0)) {
    iVar4 = FUN_00434d24(0,0,0,0,auStack_8c,0x20);
    if (iVar4 == 0) {
      memmove(auStack_88,auStack_84,5);
      iVar4 = atcab_challenge_seed_update(&local_54,auStack_ac);
      if (iVar4 == 0) {
        memset(local_d0,0,0x24);
        local_34 = local_d0;
        local_40 = 0;
        local_3c = &local_54;
        local_38 = auStack_ac;
        iVar4 = atcah_nonce(&local_40);
        if (iVar4 == 0) {
          local_30 = CONCAT22(0x1502,param_5 << 8);
          local_30 = CONCAT31(local_30._0_3_,(char)(param_5 >> 8));
          iVar4 = atcab_gendig(2,param_5,&local_30,4);
          if (iVar4 == 0) {
            local_64 = auStack_8c;
            local_58 = local_d0;
            local_68 = 0;
            _local_6c = CONCAT13(2,(uint3)param_5);
            local_60 = param_4;
            local_5c = &local_30;
            iVar4 = atcah_gen_dig(&local_6c);
            if (iVar4 == 0) {
              iVar4 = atcab_read_zone(0x82,param_1,param_2,0,param_3,0x20);
              if (iVar4 == 0) {
                iVar1 = 0;
                do {
                  pbVar2 = (byte *)(param_3 + iVar1);
                  pbVar3 = local_d0 + iVar1;
                  iVar1 = iVar1 + 1;
                  *pbVar2 = *pbVar3 ^ *pbVar2;
                } while (iVar1 != 0x20);
              }
            }
          }
        }
      }
    }
  }
  atidle();
  return iVar4;
}


