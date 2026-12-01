/* 0040493c FUN_0040493c */

void FUN_0040493c(int param_1,int param_2,uint param_3)

{
  byte *pbVar1;
  uint uVar2;
  byte local_70;
  byte local_6f;
  byte local_6e;
  byte local_6d;
  byte local_6c;
  byte local_6b;
  byte local_6a;
  byte local_69;
  byte local_68;
  byte local_67;
  byte local_66;
  byte local_65;
  byte local_64;
  byte local_63;
  byte local_62;
  byte local_61;
  byte *local_60;
  void *local_5c;
  uint local_58;
  uint local_54;
  uint local_50;
  uint local_4c;
  uint local_48;
  uint local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  
  local_18 = param_3 & 0xffff;
  if (local_18 != 0) {
    local_1c = 0;
    local_54 = 0;
    local_20 = 0;
    local_28 = 0;
    local_2c = 0;
    local_30 = 0;
    local_34 = 0;
    local_38 = 0;
    local_3c = 0;
    local_40 = 0;
    local_44 = 0;
    local_48 = 0;
    local_58 = 0;
    local_50 = 0;
    local_4c = 0;
    local_24 = 0;
    uVar2 = 0;
    do {
      local_5c = (void *)(param_1 + uVar2);
      memcpy(&local_70,local_5c,0x10);
      local_60 = (byte *)(param_2 + uVar2);
      FUN_004042ec(local_5c,local_60,PTR_DAT_00404adc);
      *local_60 = *local_60 ^ (byte)local_24;
      pbVar1 = (byte *)(param_2 + uVar2 + 1);
      *pbVar1 = *pbVar1 ^ (byte)local_4c;
      pbVar1 = (byte *)(param_2 + uVar2 + 2);
      *pbVar1 = *pbVar1 ^ (byte)local_50;
      pbVar1 = (byte *)(param_2 + uVar2 + 3);
      *pbVar1 = *pbVar1 ^ (byte)local_58;
      pbVar1 = (byte *)(param_2 + uVar2 + 4);
      *pbVar1 = *pbVar1 ^ (byte)local_48;
      pbVar1 = (byte *)(param_2 + uVar2 + 5);
      *pbVar1 = *pbVar1 ^ (byte)local_44;
      pbVar1 = (byte *)(param_2 + uVar2 + 6);
      *pbVar1 = *pbVar1 ^ (byte)local_40;
      pbVar1 = (byte *)(param_2 + uVar2 + 7);
      *pbVar1 = *pbVar1 ^ (byte)local_3c;
      pbVar1 = (byte *)(param_2 + uVar2 + 8);
      *pbVar1 = *pbVar1 ^ (byte)local_38;
      pbVar1 = (byte *)(param_2 + uVar2 + 9);
      *pbVar1 = *pbVar1 ^ (byte)local_34;
      pbVar1 = (byte *)(param_2 + uVar2 + 10);
      *pbVar1 = *pbVar1 ^ (byte)local_30;
      pbVar1 = (byte *)(param_2 + uVar2 + 0xb);
      *pbVar1 = *pbVar1 ^ (byte)local_2c;
      pbVar1 = (byte *)(param_2 + uVar2 + 0xc);
      *pbVar1 = *pbVar1 ^ (byte)local_28;
      pbVar1 = (byte *)(param_2 + uVar2 + 0xd);
      *pbVar1 = *pbVar1 ^ (byte)local_20;
      pbVar1 = (byte *)(param_2 + uVar2 + 0xe);
      *pbVar1 = *pbVar1 ^ (byte)local_54;
      pbVar1 = (byte *)(param_2 + uVar2 + 0xf);
      uVar2 = uVar2 + 0x10 & 0xffff;
      *pbVar1 = *pbVar1 ^ (byte)local_1c;
      local_24 = (uint)local_70;
      local_4c = (uint)local_6f;
      local_50 = (uint)local_6e;
      local_58 = (uint)local_6d;
      local_48 = (uint)local_6c;
      local_44 = (uint)local_6b;
      local_40 = (uint)local_6a;
      local_3c = (uint)local_69;
      local_38 = (uint)local_68;
      local_34 = (uint)local_67;
      local_30 = (uint)local_66;
      local_2c = (uint)local_65;
      local_28 = (uint)local_64;
      local_20 = (uint)local_63;
      local_54 = (uint)local_62;
      local_1c = (uint)local_61;
    } while (uVar2 < local_18);
  }
  return;
}


