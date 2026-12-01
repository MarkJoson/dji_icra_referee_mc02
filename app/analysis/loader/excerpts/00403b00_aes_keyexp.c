/* 00403b00 FUN_00403b00 */

void FUN_00403b00(undefined4 *param_1,undefined4 *param_2)

{
  byte bVar1;
  undefined *puVar2;
  byte *pbVar3;
  uint uVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  uint uVar10;
  
  if (((((uint)param_2 | (uint)param_1) & 3) == 0) &&
     (param_2 + 1 <= param_1 || param_1 + 1 <= param_2)) {
    *param_2 = *param_1;
    param_2[1] = param_1[1];
    param_2[2] = param_1[2];
    param_2[3] = param_1[3];
  }
  else {
    *(undefined1 *)param_2 = *(undefined1 *)param_1;
    *(undefined1 *)((int)param_2 + 1) = *(undefined1 *)((int)param_1 + 1);
    *(undefined1 *)((int)param_2 + 2) = *(undefined1 *)((int)param_1 + 2);
    *(undefined1 *)((int)param_2 + 3) = *(undefined1 *)((int)param_1 + 3);
    *(undefined1 *)(param_2 + 1) = *(undefined1 *)(param_1 + 1);
    *(undefined1 *)((int)param_2 + 5) = *(undefined1 *)((int)param_1 + 5);
    *(undefined1 *)((int)param_2 + 6) = *(undefined1 *)((int)param_1 + 6);
    *(undefined1 *)((int)param_2 + 7) = *(undefined1 *)((int)param_1 + 7);
    *(undefined1 *)(param_2 + 2) = *(undefined1 *)(param_1 + 2);
    *(undefined1 *)((int)param_2 + 9) = *(undefined1 *)((int)param_1 + 9);
    *(undefined1 *)((int)param_2 + 10) = *(undefined1 *)((int)param_1 + 10);
    *(undefined1 *)((int)param_2 + 0xb) = *(undefined1 *)((int)param_1 + 0xb);
    *(undefined1 *)(param_2 + 3) = *(undefined1 *)(param_1 + 3);
    *(undefined1 *)((int)param_2 + 0xd) = *(undefined1 *)((int)param_1 + 0xd);
    *(undefined1 *)((int)param_2 + 0xe) = *(undefined1 *)((int)param_1 + 0xe);
    *(undefined1 *)((int)param_2 + 0xf) = *(undefined1 *)((int)param_1 + 0xf);
  }
  uVar10 = 4;
  pbVar3 = (byte *)(param_2 + 3);
  do {
    puVar2 = PTR_DAT_00403c78;
    bVar6 = *pbVar3;
    bVar9 = pbVar3[1];
    bVar7 = pbVar3[2];
    bVar5 = pbVar3[3];
    if ((uVar10 & 3) == 0) {
      bVar1 = PTR_DAT_00403c74[(uint)(bVar9 >> 4) * 0x10 + (bVar9 & 0xf)];
      bVar9 = PTR_DAT_00403c74[(uint)(bVar7 >> 4) * 0x10 + (bVar7 & 0xf)];
      bVar7 = PTR_DAT_00403c74[(uint)(bVar5 >> 4) * 0x10 + (bVar5 & 0xf)];
      bVar5 = PTR_DAT_00403c74[(uint)(bVar6 >> 4) * 0x10 + (bVar6 & 0xf)];
      if (uVar10 >> 2 == 1) {
        *PTR_DAT_00403c78 = 1;
        bVar6 = 1;
      }
      else {
        *PTR_DAT_00403c78 = 2;
        uVar4 = (uVar10 >> 2) - 1 & 0xff;
        bVar6 = 4;
        if (uVar4 == 1) {
          bVar6 = 2;
        }
        else {
          while (uVar4 = uVar4 - 1 & 0xff, 1 < uVar4) {
            while (bVar8 = bVar6 & 0x80, bVar6 = bVar6 << 1, bVar8 != 0) {
              bVar6 = bVar6 ^ 0x1b;
              uVar4 = uVar4 - 1 & 0xff;
              if (uVar4 < 2) goto LAB_00403bdc;
            }
          }
LAB_00403bdc:
          *puVar2 = bVar6;
        }
      }
      bVar9 = puVar2[1] ^ bVar9;
      bVar6 = bVar6 ^ bVar1;
      bVar7 = puVar2[2] ^ bVar7;
      bVar5 = puVar2[3] ^ bVar5;
    }
    uVar10 = uVar10 + 1 & 0xff;
    pbVar3[4] = bVar6 ^ pbVar3[-0xc];
    pbVar3[5] = bVar9 ^ pbVar3[-0xb];
    pbVar3[6] = bVar7 ^ pbVar3[-10];
    pbVar3[7] = bVar5 ^ pbVar3[-9];
    pbVar3 = pbVar3 + 4;
    if (uVar10 == 0x2c) {
      return;
    }
  } while( true );
}


