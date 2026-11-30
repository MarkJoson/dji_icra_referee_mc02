/* 0042cef4 RobotState_ModuleInUseUpdate */

void RobotState_ModuleInUseUpdate(byte *param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  uint uVar8;
  char cVar10;
  uint uVar9;
  uint uVar11;
  uint uVar12;
  byte bVar13;
  uint uVar14;
  char cVar16;
  uint uVar15;
  char cVar18;
  uint uVar17;
  char cVar20;
  uint uVar19;
  uint uVar21;
  uint uVar22;
  byte bVar23;
  undefined8 uVar24;
  
  bVar1 = param_1[1];
  uVar9 = (uint)(*param_1 >> 4) + (*param_1 & 0xf);
  cVar10 = (char)uVar9;
  bVar2 = param_1[5];
  bVar6 = (param_1[2] & 3) + (bVar1 >> 6);
  bVar23 = param_1[4] >> 1 & 1;
  bVar3 = param_1[2];
  uVar22 = param_1[4] >> 3 & 7;
  bVar13 = param_1[1] & 0xf;
  uVar21 = param_1[5] >> 3 & 3;
  uVar19 = bVar1 >> 4 & 3;
  cVar20 = (char)uVar19;
  uVar17 = bVar3 >> 2 & 3;
  cVar18 = (char)uVar17;
  uVar15 = bVar3 >> 4 & 3;
  cVar16 = (char)uVar15;
  bVar5 = bVar3 >> 6;
  uVar14 = (uint)bVar5;
  bVar7 = bVar13;
  if ((param_1[1] & 0xf) != 0) {
    bVar7 = 1;
  }
  if ((bVar1 >> 4 & 3) != 0) {
    cVar20 = '\x01';
  }
  if ((bVar3 >> 2 & 3) != 0) {
    cVar18 = '\x01';
  }
  if ((bVar3 >> 4 & 3) != 0) {
    cVar16 = '\x01';
  }
  if (uVar14 != 0) {
    bVar5 = 1;
  }
  if (10 < uVar9) {
    cVar10 = '\n';
  }
  if (3 < bVar6) {
    bVar6 = 3;
  }
  DAT_00491e28 = (char)uVar22 + bVar23 + (char)(bVar2 & 3) + (char)uVar21 + bVar7 + cVar20 + cVar18
                 + cVar16 + bVar5 + cVar10 + bVar6;
  if (DAT_00491e10 == '\x02') {
    DAT_00491e28 = DAT_00491e28 + '\x01';
  }
  uVar11 = 0;
  uVar12 = 0;
  for (uVar8 = 0; uVar8 < uVar9; uVar8 = uVar8 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar8 + 1);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  for (bVar5 = 0; bVar5 < bVar13; bVar5 = bVar5 + 1) {
    uVar24 = __ashldi3(0,1,bVar5);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  for (uVar9 = 0; uVar9 < uVar19; uVar9 = uVar9 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar9 + 0x11);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  bVar5 = 0;
  while (bVar4 = bVar5 < bVar23, bVar5 = bVar5 + 1, bVar4) {
    uVar12 = uVar12 | 0x40000;
  }
  for (uVar9 = 0; uVar9 < uVar22; uVar9 = uVar9 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar9 + 0x13);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  for (uVar9 = 0; uVar9 < (bVar2 & 3); uVar9 = uVar9 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar9 + 0x1a);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  for (uVar9 = 0; uVar9 < uVar21; uVar9 = uVar9 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar9 + 0x1d);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar12 = (uint)uVar24 | uVar12;
  }
  if ((bVar1 & 0xc0) == 0x40) {
    uVar9 = uVar12 | 0x800;
  }
  else {
    uVar9 = uVar12 | 0x2800;
    DAT_00491e34 = uVar12;
    if ((bVar1 & 0xc0) != 0x80) goto LAB_0042d25c;
  }
  DAT_00491e34 = uVar9;
LAB_0042d25c:
  if ((bVar3 & 3) == 1) {
    DAT_00491e34 = DAT_00491e34 | 0x1000;
  }
  uVar9 = DAT_00491e34;
  DAT_00491e30 = uVar11;
  for (uVar19 = 0; uVar19 < uVar17; uVar19 = uVar19 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar19 + 0xf);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar9 = (uint)uVar24 | uVar9;
  }
  for (uVar17 = 0; uVar17 < uVar15; uVar17 = uVar17 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar17 + 0xe);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar9 = (uint)uVar24 | uVar9;
  }
  for (uVar15 = 0; uVar15 < uVar14; uVar15 = uVar15 + 1 & 0xff) {
    uVar24 = __ashldi3(0,1,uVar15 + 0x10);
    uVar11 = (uint)((ulonglong)uVar24 >> 0x20) | uVar11;
    uVar9 = (uint)uVar24 | uVar9;
  }
  DAT_00491e30 = uVar11;
  DAT_00491e34 = uVar9;
  return;
}


