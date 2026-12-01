/* 004022c8 FUN_004022c8 */

void FUN_004022c8(byte *param_1,byte *param_2,byte *param_3)

{
  byte bVar1;
  byte bVar2;
  uint uVar3;
  uint uVar4;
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
  
  bVar7 = *param_2;
  bVar5 = *param_1;
  bVar9 = bVar5;
  if ((bVar7 & 1) == 0) {
    bVar9 = 0;
  }
  uVar3 = (bVar5 & 0x7f) << 1;
  if ((char)bVar5 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 1 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 2 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 3 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 4 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 5 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 6 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  bVar5 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar5 = bVar5 ^ 0x1b;
  }
  bVar1 = param_2[1];
  bVar6 = param_1[3];
  bVar10 = bVar6;
  if ((bVar1 & 1) == 0) {
    bVar10 = 0;
  }
  uVar3 = (bVar6 & 0x7f) << 1;
  if ((char)bVar6 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 1 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 2 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 3 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 4 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 5 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 6 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  bVar6 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar6 = bVar6 ^ 0x1b;
  }
  bVar2 = param_2[2];
  bVar11 = param_1[2];
  bVar12 = bVar11;
  if ((bVar2 & 1) == 0) {
    bVar12 = 0;
  }
  uVar3 = (bVar11 & 0x7f) << 1;
  if ((char)bVar11 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 1 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 2 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 3 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 4 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 5 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 6 & 1) == 0) {
    bVar12 = bVar11;
  }
  bVar11 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar11 = bVar11 ^ 0x1b;
  }
  bVar8 = param_2[3];
  bVar13 = param_1[1];
  bVar14 = bVar13;
  if ((bVar8 & 1) == 0) {
    bVar14 = 0;
  }
  uVar3 = (bVar13 & 0x7f) << 1;
  if ((char)bVar13 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 1 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 2 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 3 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 4 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 5 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 6 & 1) == 0) {
    bVar14 = bVar13;
  }
  bVar13 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar13 = bVar13 ^ 0x1b;
  }
  if ((char)bVar1 < '\0') {
    bVar10 = bVar6 ^ bVar10;
  }
  if ((char)bVar7 < '\0') {
    bVar9 = bVar5 ^ bVar9;
  }
  if ((char)bVar2 < '\0') {
    bVar12 = bVar11 ^ bVar12;
  }
  bVar7 = bVar13 ^ bVar14;
  if (-1 < (char)bVar8) {
    bVar7 = bVar14;
  }
  *param_3 = bVar7 ^ bVar9 ^ bVar10 ^ bVar12;
  bVar7 = *param_2;
  bVar5 = param_1[1];
  bVar9 = bVar5;
  if ((bVar7 & 1) == 0) {
    bVar9 = 0;
  }
  uVar3 = (bVar5 & 0x7f) << 1;
  if ((char)bVar5 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 1 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 2 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 3 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 4 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 5 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 6 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  bVar5 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar5 = bVar5 ^ 0x1b;
  }
  bVar1 = param_2[1];
  bVar6 = *param_1;
  bVar10 = bVar6;
  if ((bVar1 & 1) == 0) {
    bVar10 = 0;
  }
  uVar3 = (bVar6 & 0x7f) << 1;
  if ((char)bVar6 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 1 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 2 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 3 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 4 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 5 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 6 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  bVar6 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar6 = bVar6 ^ 0x1b;
  }
  bVar2 = param_2[2];
  bVar11 = param_1[3];
  bVar12 = bVar11;
  if ((bVar2 & 1) == 0) {
    bVar12 = 0;
  }
  uVar3 = (bVar11 & 0x7f) << 1;
  if ((char)bVar11 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 1 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 2 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 3 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 4 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 5 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 6 & 1) == 0) {
    bVar12 = bVar11;
  }
  bVar11 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar11 = bVar11 ^ 0x1b;
  }
  bVar8 = param_2[3];
  bVar13 = param_1[2];
  bVar14 = bVar13;
  if ((bVar8 & 1) == 0) {
    bVar14 = 0;
  }
  uVar3 = (bVar13 & 0x7f) << 1;
  if ((char)bVar13 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 1 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 2 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 3 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 4 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 5 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 6 & 1) == 0) {
    bVar14 = bVar13;
  }
  bVar13 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar13 = bVar13 ^ 0x1b;
  }
  if ((char)bVar1 < '\0') {
    bVar10 = bVar6 ^ bVar10;
  }
  if ((char)bVar7 < '\0') {
    bVar9 = bVar5 ^ bVar9;
  }
  if ((char)bVar2 < '\0') {
    bVar12 = bVar11 ^ bVar12;
  }
  bVar7 = bVar13 ^ bVar14;
  if (-1 < (char)bVar8) {
    bVar7 = bVar14;
  }
  param_3[1] = bVar7 ^ bVar9 ^ bVar10 ^ bVar12;
  bVar7 = *param_2;
  bVar5 = param_1[2];
  bVar9 = bVar5;
  if ((bVar7 & 1) == 0) {
    bVar9 = 0;
  }
  uVar3 = (bVar5 & 0x7f) << 1;
  if ((char)bVar5 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 1 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 2 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 3 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 4 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 5 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 6 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  bVar5 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar5 = bVar5 ^ 0x1b;
  }
  bVar1 = param_2[1];
  bVar6 = param_1[1];
  bVar10 = bVar6;
  if ((bVar1 & 1) == 0) {
    bVar10 = 0;
  }
  uVar3 = (bVar6 & 0x7f) << 1;
  if ((char)bVar6 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 1 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 2 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 3 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 4 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 5 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 6 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  bVar6 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar6 = bVar6 ^ 0x1b;
  }
  bVar2 = param_2[2];
  bVar11 = *param_1;
  bVar12 = bVar11;
  if ((bVar2 & 1) == 0) {
    bVar12 = 0;
  }
  uVar3 = (bVar11 & 0x7f) << 1;
  if ((char)bVar11 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 1 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 2 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 3 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 4 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 5 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar12 = (byte)uVar4 ^ bVar11;
  if ((bVar2 >> 6 & 1) == 0) {
    bVar12 = bVar11;
  }
  bVar11 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar11 = bVar11 ^ 0x1b;
  }
  bVar8 = param_2[3];
  bVar13 = param_1[3];
  bVar14 = bVar13;
  if ((bVar8 & 1) == 0) {
    bVar14 = 0;
  }
  uVar3 = (bVar13 & 0x7f) << 1;
  if ((char)bVar13 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 1 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 2 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 3 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 4 & 1) == 0) {
    bVar14 = bVar13;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar13 = (byte)uVar3 ^ bVar14;
  if ((bVar8 >> 5 & 1) == 0) {
    bVar13 = bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar14 = (byte)uVar4 ^ bVar13;
  if ((bVar8 >> 6 & 1) == 0) {
    bVar14 = bVar13;
  }
  bVar13 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar13 = bVar13 ^ 0x1b;
  }
  if ((char)bVar1 < '\0') {
    bVar10 = bVar6 ^ bVar10;
  }
  if ((char)bVar7 < '\0') {
    bVar9 = bVar5 ^ bVar9;
  }
  if ((char)bVar2 < '\0') {
    bVar12 = bVar11 ^ bVar12;
  }
  bVar7 = bVar13 ^ bVar14;
  if (-1 < (char)bVar8) {
    bVar7 = bVar14;
  }
  param_3[2] = bVar7 ^ bVar9 ^ bVar10 ^ bVar12;
  bVar7 = *param_2;
  bVar5 = param_1[3];
  bVar9 = bVar5;
  if ((bVar7 & 1) == 0) {
    bVar9 = 0;
  }
  uVar3 = (bVar5 & 0x7f) << 1;
  if ((char)bVar5 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 1 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 2 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 3 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 4 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar7 >> 5 & 1) != 0) {
    bVar9 = (byte)uVar3 ^ bVar9;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar7 >> 6 & 1) != 0) {
    bVar9 = (byte)uVar4 ^ bVar9;
  }
  bVar5 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar5 = bVar5 ^ 0x1b;
  }
  bVar1 = param_2[1];
  bVar6 = param_1[2];
  bVar10 = bVar6;
  if ((bVar1 & 1) == 0) {
    bVar10 = 0;
  }
  uVar3 = (bVar6 & 0x7f) << 1;
  if ((char)bVar6 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 1 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 2 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 3 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 4 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar1 >> 5 & 1) != 0) {
    bVar10 = (byte)uVar3 ^ bVar10;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar1 >> 6 & 1) != 0) {
    bVar10 = (byte)uVar4 ^ bVar10;
  }
  bVar6 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar6 = bVar6 ^ 0x1b;
  }
  bVar2 = param_2[2];
  bVar11 = param_1[1];
  bVar12 = bVar11;
  if ((bVar2 & 1) == 0) {
    bVar12 = 0;
  }
  uVar3 = (bVar11 & 0x7f) << 1;
  if ((char)bVar11 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar11 = (byte)uVar3 ^ bVar12;
  if ((bVar2 >> 1 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar2 >> 2 & 1) != 0) {
    bVar11 = (byte)uVar4 ^ bVar11;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar12 = (byte)uVar3 ^ bVar11;
  if ((bVar2 >> 3 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar11 = (byte)uVar4 ^ bVar12;
  if ((bVar2 >> 4 & 1) == 0) {
    bVar11 = bVar12;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  bVar12 = (byte)uVar3 ^ bVar11;
  if ((bVar2 >> 5 & 1) == 0) {
    bVar12 = bVar11;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  bVar11 = (byte)uVar4 ^ bVar12;
  if ((bVar2 >> 6 & 1) == 0) {
    bVar11 = bVar12;
  }
  bVar12 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar12 = bVar12 ^ 0x1b;
  }
  bVar8 = *param_1;
  bVar13 = param_2[3];
  bVar14 = bVar8;
  if ((bVar13 & 1) == 0) {
    bVar14 = 0;
  }
  uVar3 = (bVar8 & 0x7f) << 1;
  if ((char)bVar8 < '\0') {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar13 >> 1 & 1) != 0) {
    bVar14 = (byte)uVar3 ^ bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar13 >> 2 & 1) != 0) {
    bVar14 = (byte)uVar4 ^ bVar14;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar13 >> 3 & 1) != 0) {
    bVar14 = (byte)uVar3 ^ bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar13 >> 4 & 1) != 0) {
    bVar14 = (byte)uVar4 ^ bVar14;
  }
  uVar3 = (uVar4 & 0x7f) << 1;
  if (uVar4 >> 7 != 0) {
    uVar3 = uVar3 ^ 0x1b;
  }
  if ((bVar13 >> 5 & 1) != 0) {
    bVar14 = (byte)uVar3 ^ bVar14;
  }
  uVar4 = (uVar3 & 0x7f) << 1;
  if (uVar3 >> 7 != 0) {
    uVar4 = uVar4 ^ 0x1b;
  }
  if ((bVar13 >> 6 & 1) != 0) {
    bVar14 = (byte)uVar4 ^ bVar14;
  }
  bVar8 = (byte)((uVar4 & 0x7f) << 1);
  if (uVar4 >> 7 != 0) {
    bVar8 = bVar8 ^ 0x1b;
  }
  if ((char)bVar1 < '\0') {
    bVar10 = bVar6 ^ bVar10;
  }
  if ((char)bVar7 < '\0') {
    bVar9 = bVar5 ^ bVar9;
  }
  if ((char)bVar2 < '\0') {
    bVar11 = bVar12 ^ bVar11;
  }
  if ((char)bVar13 < '\0') {
    bVar14 = bVar8 ^ bVar14;
  }
  param_3[3] = bVar14 ^ bVar9 ^ bVar10 ^ bVar11;
  return;
}


