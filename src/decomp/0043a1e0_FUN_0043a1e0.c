/* 0043a1e0 FUN_0043a1e0 */

void FUN_0043a1e0(int param_1,int param_2,int param_3)

{
  undefined1 *puVar1;
  undefined1 *puVar2;
  uint *puVar3;
  int iVar4;
  undefined1 *puVar5;
  uint uVar6;
  undefined4 *puVar7;
  undefined1 *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  int_u *piVar12;
  uint uVar13;
  int iVar14;
  unsigned char __pad16[16]; unsigned char __frame[300];
#define local_140 (*( undefined4 * )( __frame + 0 ))
#define local_13c (*( uint (*)[15] )( __frame + 4 ))
#define local_40 (*( uint (*)[9] )( __frame + 256 ))

  undefined1 auStack_fd [129];
  uint auStack_7c [15];

  puVar8 = (undefined1 *)(param_2 + 3);
  for (iVar14 = 0; iVar14 != param_3; iVar14 = iVar14 + 1) {
    puVar1 = (undefined1 *)((int)&local_140 + 3);
    puVar5 = puVar8;
    do {
      puVar2 = puVar1 + 4;
      *puVar1 = *puVar5;
      puVar1[-1] = puVar5[-1];
      puVar1[-2] = puVar5[-2];
      puVar1[-3] = puVar5[-3];
      puVar1 = puVar2;
      puVar5 = puVar5 + 4;
    } while (puVar2 != auStack_fd);
    puVar3 = local_13c;
    do {
      uVar9 = *puVar3;
      uVar6 = puVar3[0xd];
      puVar3[0xf] = puVar3[8] + puVar3[-1] +
                    ((uVar9 >> 0x12 | uVar9 << 0xe) ^ (uVar9 >> 7 | uVar9 << 0x19) ^ uVar9 >> 3) +
                    ((uVar6 >> 0x13 | uVar6 << 0xd) ^ (uVar6 >> 0x11 | uVar6 << 0xf) ^ uVar6 >> 10);
      puVar3 = puVar3 + 1;
    } while (puVar3 != auStack_7c);
    iVar4 = 0;
    do {
      puVar7 = (undefined4 *)((int)local_40 + iVar4);
      iVar10 = param_1 + iVar4;
      iVar4 = iVar4 + 4;
      *puVar7 = *(undefined4 *)(iVar10 + 0x88);
    } while (iVar4 != 0x20);
    iVar4 = 0;
    uVar6 = local_40[1];
    uVar9 = local_40[5];
    while( true ) {
      uVar13 = local_40[6];
      uVar11 = local_40[2];
      local_40[1] = local_40[0];
      local_40[5] = local_40[4];
      iVar10 = *(int_u *)((int)local_13c + iVar4 + -4) + *(int_u *)((int)&DAT_00473da4 + iVar4) +
               ((local_40[5] >> 0xb | local_40[5] << 0x15) ^
                (local_40[5] >> 6 | local_40[5] << 0x1a) ^ (local_40[5] >> 0x19 | local_40[5] << 7))
               + (~local_40[5] & uVar13 ^ uVar9 & local_40[5]) + local_40[7];
      local_40[4] = local_40[3] + iVar10;
      iVar4 = iVar4 + 4;
      local_40[0] = ((uVar11 ^ uVar6) & local_40[1] ^ uVar11 & uVar6) +
                    ((local_40[1] >> 0xd | local_40[1] << 0x13) ^
                     (local_40[1] >> 2 | local_40[1] << 0x1e) ^
                    (local_40[1] >> 0x16 | local_40[1] << 10)) + iVar10;
      if (iVar4 == 0x100) break;
      local_40[2] = uVar6;
      uVar6 = local_40[1];
      local_40[6] = uVar9;
      uVar9 = local_40[5];
      local_40[3] = uVar11;
      local_40[7] = uVar13;
    }
    local_40[2] = uVar6;
    local_40[6] = uVar9;
    local_40[7] = uVar13;
    local_40[3] = uVar11;
    iVar4 = 0;
    do {
      iVar10 = param_1 + iVar4;
      piVar12 = (int_u *)((int)local_40 + iVar4);
      iVar4 = iVar4 + 4;
      *(int_u *)(iVar10 + 0x88) = *(int_u *)(iVar10 + 0x88) + *piVar12;
    } while (iVar4 != 0x20);
    puVar8 = puVar8 + 0x40;
  }
  return;
}


