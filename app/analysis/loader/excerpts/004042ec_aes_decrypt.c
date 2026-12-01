/* 004042ec FUN_004042ec */

void FUN_004042ec(byte *param_1,byte *param_2,byte *param_3)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  byte bVar12;
  byte bVar13;
  byte bVar14;
  byte bVar15;
  byte bVar16;
  byte bVar17;
  byte bVar18;
  byte bVar19;
  byte bVar20;
  byte bVar21;
  byte bVar22;
  byte bVar23;
  byte bVar24;
  byte bVar25;
  byte bVar26;
  byte bVar27;
  byte bVar28;
  byte bVar29;
  byte bVar30;
  byte *pbVar31;
  uint uVar32;
  uint uVar33;
  uint uVar34;
  uint uVar35;
  uint uVar36;
  byte *pbVar37;
  byte *pbVar38;
  byte local_48 [4];
  byte local_44 [4];
  byte local_40 [4];
  byte local_3c [4];
  byte local_38;
  byte local_37;
  byte local_36;
  byte local_35;
  byte local_34;
  byte local_33;
  byte local_32;
  byte local_31;
  undefined1 auStack_30 [8];
  byte *local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  
  local_48[0] = param_3[0xa0] ^ *param_1;
  local_44[0] = param_3[0xa1] ^ param_1[1];
  local_40[0] = param_3[0xa2] ^ param_1[2];
  local_3c[0] = param_3[0xa3] ^ param_1[3];
  local_48[1] = param_3[0xa4] ^ param_1[4];
  local_44[1] = param_3[0xa5] ^ param_1[5];
  local_40[1] = param_3[0xa6] ^ param_1[6];
  local_3c[1] = param_3[0xa7] ^ param_1[7];
  local_48[2] = param_3[0xa8] ^ param_1[8];
  local_44[2] = param_3[0xa9] ^ param_1[9];
  pbVar38 = param_3 + 0x90;
  local_40[2] = param_3[0xaa] ^ param_1[10];
  local_3c[2] = param_3[0xab] ^ param_1[0xb];
  local_48[3] = param_3[0xac] ^ param_1[0xc];
  local_44[3] = param_3[0xad] ^ param_1[0xd];
  local_40[3] = param_1[0xe] ^ param_3[0xae];
  local_3c[3] = param_1[0xf] ^ param_3[0xaf];
  local_24 = 9;
  local_28 = local_44;
  do {
    uVar32 = (uint)local_44[2];
    uVar33 = (uint)local_44[1];
    uVar34 = (uint)local_40[0];
    uVar35 = (uint)local_44[0];
    uVar36 = (uint)local_40[1];
    local_1c = (uint)local_3c[0];
    local_20 = (uint)local_48[0];
    bVar1 = local_44[0] >> 4;
    bVar2 = local_44[1] >> 4;
    bVar3 = local_44[2] >> 4;
    bVar4 = local_40[0] >> 4;
    bVar5 = local_40[1] >> 4;
    local_48[0] = PTR_DAT_00404854[(local_20 & 0xfffffff0) + (local_20 & 0xf)] ^ *pbVar38;
    local_44[0] = pbVar38[1] ^
                  PTR_DAT_00404854[(uint)(local_44[3] >> 4) * 0x10 + (local_44[3] & 0xf)];
    local_40[0] = pbVar38[2] ^
                  PTR_DAT_00404854[(uint)(local_40[2] >> 4) * 0x10 + (local_40[2] & 0xf)];
    local_3c[0] = PTR_DAT_00404854[(uint)(local_3c[1] >> 4) * 0x10 + (local_3c[1] & 0xf)] ^
                  pbVar38[3];
    local_48[1] = pbVar38[4] ^
                  PTR_DAT_00404854[(uint)(local_48[1] >> 4) * 0x10 + (local_48[1] & 0xf)];
    local_44[1] = pbVar38[5] ^ PTR_DAT_00404854[(uint)bVar1 * 0x10 + (uVar35 & 0xf)];
    local_40[1] = pbVar38[6] ^
                  PTR_DAT_00404854[(uint)(local_40[3] >> 4) * 0x10 + (local_40[3] & 0xf)];
    local_3c[1] = PTR_DAT_00404854[(uint)(local_3c[2] >> 4) * 0x10 + (local_3c[2] & 0xf)] ^
                  pbVar38[7];
    local_48[2] = pbVar38[8] ^
                  PTR_DAT_00404854[(uint)(local_48[2] >> 4) * 0x10 + (local_48[2] & 0xf)];
    local_44[2] = pbVar38[9] ^ PTR_DAT_00404854[(uint)bVar2 * 0x10 + (uVar33 & 0xf)];
    local_40[2] = pbVar38[10] ^ PTR_DAT_00404854[(uint)bVar4 * 0x10 + (uVar34 & 0xf)];
    local_3c[2] = PTR_DAT_00404854[(uint)(local_3c[3] >> 4) * 0x10 + (local_3c[3] & 0xf)] ^
                  pbVar38[0xb];
    local_48[3] = pbVar38[0xc] ^
                  PTR_DAT_00404854[(uint)(local_48[3] >> 4) * 0x10 + (local_48[3] & 0xf)];
    local_44[3] = pbVar38[0xd] ^ PTR_DAT_00404854[(uint)bVar3 * 0x10 + (uVar32 & 0xf)];
    local_40[3] = pbVar38[0xe] ^ PTR_DAT_00404854[(uint)bVar5 * 0x10 + (uVar36 & 0xf)];
    local_3c[3] = PTR_DAT_00404854[(local_1c & 0xfffffff0) + (local_1c & 0xf)] ^ pbVar38[0xf];
    pbVar37 = local_48;
    memcpy(auStack_30,PTR_DAT_00404858,4);
    do {
      local_34 = *pbVar37;
      local_33 = pbVar37[4];
      local_32 = pbVar37[8];
      local_31 = pbVar37[0xc];
      FUN_004022c8(auStack_30,&local_34,&local_38);
      pbVar31 = local_28;
      bVar3 = local_35;
      bVar2 = local_36;
      bVar1 = local_37;
      *pbVar37 = local_38;
      pbVar37[4] = bVar1;
      pbVar37[8] = bVar2;
      pbVar37[0xc] = bVar3;
      pbVar37 = pbVar37 + 1;
    } while (pbVar37 != pbVar31);
    pbVar38 = pbVar38 + -0x10;
    local_24 = local_24 - 1 & 0xff;
  } while (local_24 != 0);
  bVar1 = PTR_DAT_00404854[(uint)(local_48[1] >> 4) * 0x10 + (local_48[1] & 0xf)];
  bVar2 = PTR_DAT_00404854[(uint)(local_48[2] >> 4) * 0x10 + (local_48[2] & 0xf)];
  bVar3 = PTR_DAT_00404854[(uint)(local_48[3] >> 4) * 0x10 + (local_48[3] & 0xf)];
  bVar4 = PTR_DAT_00404854[(uint)(local_44[3] >> 4) * 0x10 + (local_44[3] & 0xf)];
  bVar5 = PTR_DAT_00404854[(uint)(local_44[0] >> 4) * 0x10 + (local_44[0] & 0xf)];
  bVar6 = PTR_DAT_00404854[(uint)(local_44[1] >> 4) * 0x10 + (local_44[1] & 0xf)];
  bVar7 = PTR_DAT_00404854[(uint)(local_44[2] >> 4) * 0x10 + (local_44[2] & 0xf)];
  bVar8 = PTR_DAT_00404854[(uint)(local_40[2] >> 4) * 0x10 + (local_40[2] & 0xf)];
  bVar9 = PTR_DAT_00404854[(uint)(local_40[3] >> 4) * 0x10 + (local_40[3] & 0xf)];
  bVar10 = PTR_DAT_00404854[(uint)(local_40[0] >> 4) * 0x10 + (local_40[0] & 0xf)];
  bVar11 = PTR_DAT_00404854[(uint)(local_40[1] >> 4) * 0x10 + (local_40[1] & 0xf)];
  bVar12 = PTR_DAT_00404854[(uint)(local_3c[1] >> 4) * 0x10 + (local_3c[1] & 0xf)];
  bVar13 = PTR_DAT_00404854[(uint)(local_3c[2] >> 4) * 0x10 + (local_3c[2] & 0xf)];
  bVar14 = PTR_DAT_00404854[(uint)(local_3c[3] >> 4) * 0x10 + (local_3c[3] & 0xf)];
  bVar15 = PTR_DAT_00404854[(uint)(local_3c[0] >> 4) * 0x10 + (local_3c[0] & 0xf)];
  bVar16 = param_3[1];
  bVar17 = param_3[2];
  bVar18 = param_3[3];
  bVar19 = param_3[4];
  bVar20 = param_3[5];
  bVar21 = param_3[6];
  bVar22 = param_3[7];
  bVar23 = param_3[8];
  bVar24 = param_3[9];
  bVar25 = param_3[10];
  bVar26 = param_3[0xb];
  bVar27 = param_3[0xc];
  bVar28 = param_3[0xd];
  bVar29 = param_3[0xe];
  bVar30 = param_3[0xf];
  *param_2 = PTR_DAT_00404854[(uint)(local_48[0] >> 4) * 0x10 + (local_48[0] & 0xf)] ^ *param_3;
  param_2[4] = bVar1 ^ bVar19;
  param_2[8] = bVar2 ^ bVar23;
  param_2[0xc] = bVar3 ^ bVar27;
  param_2[1] = bVar4 ^ bVar16;
  param_2[5] = bVar20 ^ bVar5;
  param_2[0xd] = bVar7 ^ bVar28;
  param_2[2] = bVar8 ^ bVar17;
  param_2[10] = bVar10 ^ bVar25;
  param_2[9] = bVar6 ^ bVar24;
  param_2[6] = bVar21 ^ bVar9;
  param_2[0xe] = bVar29 ^ bVar11;
  param_2[3] = bVar12 ^ bVar18;
  param_2[7] = bVar22 ^ bVar13;
  param_2[0xb] = bVar14 ^ bVar26;
  param_2[0xf] = bVar15 ^ bVar30;
  return;
}


