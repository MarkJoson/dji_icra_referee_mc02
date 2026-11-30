/* 004358dc atcab_write_enc */

int atcab_write_enc(undefined2 param_1,undefined1 param_2,int param_3,int param_4,ushort param_5)

{
  int iVar1;
  undefined1 auStack_128 [36];
  undefined1 auStack_104 [32];
  undefined1 auStack_e4 [32];
  undefined1 auStack_c4 [32];
  undefined1 auStack_a4 [4];
  undefined1 auStack_a0 [4];
  undefined1 auStack_9c [24];
  undefined1 local_84 [2];
  undefined2 local_82;
  undefined1 *local_80;
  int local_7c;
  undefined1 *local_78;
  undefined1 *local_74;
  undefined1 *local_70;
  undefined1 local_6c;
  uint3 uStack_6b;
  undefined4 local_68;
  undefined1 *local_64;
  int local_60;
  undefined4 *local_5c;
  undefined1 *local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 *local_3c;
  undefined1 *local_38;
  undefined1 *local_34;
  undefined4 local_30;
  undefined2 local_2c [2];
  
  local_54 = 0;
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = 0;
  memset(auStack_c4,0,0x20);
  memset(auStack_e4,0,0x20);
  memset(auStack_104,0,0x20);
  local_30 = 0;
  iVar1 = 0xe2;
  if ((param_3 != 0) && (param_4 != 0)) {
    iVar1 = FUN_00434d24(0,0,0,0,auStack_a4,0x20);
    if (iVar1 == 0) {
      memmove(auStack_a0,auStack_9c,5);
      memset(auStack_128,0,0x24);
      local_3c = &local_54;
      local_34 = auStack_128;
      local_40 = 0;
      local_38 = auStack_c4;
      iVar1 = atcab_challenge_seed_update(local_3c,auStack_c4);
      if (iVar1 == 0) {
        iVar1 = atcah_nonce(&local_40);
        local_5c = &local_30;
        if (iVar1 == 0) {
          local_30 = CONCAT22(0x1502,param_5 << 8);
          local_30 = CONCAT31(local_30._0_3_,(char)(param_5 >> 8));
          iVar1 = atcab_gendig(2,param_5,local_5c,4);
          if (iVar1 == 0) {
            local_64 = auStack_a4;
            local_58 = auStack_128;
            local_68 = 0;
            _local_6c = CONCAT13(2,(uint3)param_5);
            local_60 = param_4;
            iVar1 = atcah_gen_dig(&local_6c);
            if (iVar1 == 0) {
              iVar1 = atcab_get_addr(2,param_1,param_2,0,local_2c);
              if (iVar1 == 0) {
                local_84[0] = 0x82;
                local_82 = local_2c[0];
                local_80 = auStack_a4;
                local_70 = auStack_128;
                local_7c = param_3;
                local_78 = auStack_e4;
                local_74 = auStack_104;
                iVar1 = atcah_write_auth_mac(local_84);
                if (iVar1 == 0) {
                  iVar1 = atcab_write(local_84[0],local_82,local_78,local_74);
                }
              }
            }
          }
        }
      }
    }
  }
  return iVar1;
}


