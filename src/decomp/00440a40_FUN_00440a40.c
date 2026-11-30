/* 00440a40 FUN_00440a40 */

void FUN_00440a40(undefined1 *param_1,undefined1 *param_2)

{
  int iVar1;
  uint uVar2;
  undefined1 *puVar3;
  byte *pbVar4;
  byte bVar5;
  byte bVar6;
  uint uVar7;
  byte bVar8;
  byte bVar9;
  
  iVar1 = 0;
  puVar3 = param_1;
  do {
    iVar1 = iVar1 + 1;
    *puVar3 = *param_2;
    puVar3[1] = param_2[1];
    puVar3[2] = param_2[2];
    puVar3[3] = param_2[3];
    puVar3 = puVar3 + 4;
    param_2 = param_2 + 4;
  } while (iVar1 != 4);
  uVar2 = 4;
  pbVar4 = param_1 + 0xc;
  do {
    bVar9 = *pbVar4;
    bVar8 = pbVar4[1];
    uVar7 = (uint)bVar8;
    bVar6 = pbVar4[2];
    bVar5 = pbVar4[3];
    if ((uVar2 & 3) == 0) {
      bVar8 = (&DAT_004743ec)[bVar6];
      bVar6 = (&DAT_004743ec)[bVar5];
      bVar5 = (&DAT_004743ec)[bVar9];
      bVar9 = (&DAT_004743ec)[uVar7] ^ (&DAT_004743e0)[uVar2 >> 2];
    }
    uVar2 = uVar2 + 1;
    pbVar4[4] = bVar9 ^ pbVar4[-0xc];
    pbVar4[5] = bVar8 ^ pbVar4[-0xb];
    pbVar4[6] = bVar6 ^ pbVar4[-10];
    pbVar4[7] = bVar5 ^ pbVar4[-9];
    pbVar4 = pbVar4 + 4;
  } while (uVar2 != 0x2c);
  return;
}


