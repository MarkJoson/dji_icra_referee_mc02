/* 9f001778 FUN_9f001778 */

/* WARNING: Removing unreachable block (ram,0x9f001b70) */
/* WARNING: Removing unreachable block (ram,0x9f001ac4) */
/* WARNING: Removing unreachable block (ram,0x9f0019c8) */
/* WARNING: Removing unreachable block (ram,0x9f001810) */
/* WARNING: Removing unreachable block (ram,0x9f0017fc) */
/* WARNING: Removing unreachable block (ram,0x9f001824) */
/* WARNING: Removing unreachable block (ram,0x9f001a78) */
/* WARNING: Removing unreachable block (ram,0x9f001b28) */
/* WARNING: Removing unreachable block (ram,0x9f001cec) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_9f001778(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint local_38;
  uint local_34;
  uint local_30 [2];
  
  iVar2 = FUN_9f0016dc();
  FUN_9f0023a0(&local_34,&local_38,local_30,0,0);
  local_34 = local_34 / 1000000;
  local_38 = local_38 / 1000000;
  local_30[0] = local_30[0] / 1000000;
  if (iVar2 == 1) {
    bVar1 = local_38 < 0x10b;
    uVar10 = 2;
    uVar6 = 3;
LAB_9f001878:
    if (!bVar1) {
      uVar10 = uVar6;
    }
  }
  else {
    uVar10 = 3;
    if (((400 < local_38) && (uVar10 = 4, 0x215 < local_38)) && (uVar10 = 5, 0x29a < local_38)) {
      bVar1 = local_38 < 0x321;
      uVar10 = 6;
      uVar6 = 7;
      goto LAB_9f001878;
    }
  }
  iVar3 = FUN_9f001708();
  if (iVar3 == 0x20) {
    _DAT_b8000108 = _DAT_b8000108 & 0xfffffffd;
    _DAT_b8000018 = 0xff;
  }
  else {
    _DAT_b8000108 = _DAT_b8000108 | 2;
    _DAT_b8000018 = 0xffff;
  }
  if (local_38 < local_30[0] << 1) {
    _DAT_b80000e4 = 0xa24;
  }
  if (local_34 < local_30[0]) {
    _DAT_b8000108 = _DAT_b8000108 | 8;
  }
  else {
    _DAT_b8000108 = _DAT_b8000108 & 0xfffffff7;
  }
  if ((((_DAT_b8050044 & 0xfffff) >> 10 == 0) && ((_DAT_b8050048 & 0xfff) >> 6 == 0)) &&
     (local_34 == local_38)) {
    _DAT_b8000108 = _DAT_b8000108 | 4;
  }
  else {
    _DAT_b8000108 = _DAT_b8000108 & 0xfffffffb;
  }
  iVar9 = uVar10 * 2;
  uVar6 = local_38;
  if (iVar2 == 1) {
    if (local_38 < 400) {
      uVar6 = 400;
    }
  }
  else {
    if (local_38 < 0x215) {
      uVar6 = 0x215;
    }
    if (iVar2 == 2) {
      _DAT_b8000108 = _DAT_b8000108 | 0x40;
      uVar11 = (uVar6 * 0x32 + 500) / 1000;
      uVar4 = 0x3f;
      if (uVar11 < 0x40) {
        uVar4 = uVar11;
      }
      _DAT_b80000b8 =
           (_DAT_b80000b8 & 0xffffff03 | 1 | uVar4 << 2) & 0xffffc3ff |
           (iVar9 + -3) * 0x400 & 0x3c00U;
      goto LAB_9f001a2c;
    }
  }
  _DAT_b8000108 = _DAT_b8000108 & 0xffffffbf;
LAB_9f001a2c:
  uVar4 = (uVar10 & 3) << 0x1c;
  if (3 < uVar10) {
    uVar4 = uVar4 | 0x80000000;
  }
  uVar12 = (uVar6 * 10 + 500) / 1000;
  uVar11 = 0xf;
  if (uVar12 < 0x10) {
    uVar11 = uVar12;
  }
  if (iVar2 == 2) {
    iVar7 = 0x78;
  }
  else {
    iVar7 = 0x4b;
  }
  uVar13 = (uVar6 * iVar7 + 500) / 1000;
  uVar8 = 0x3f;
  if (uVar13 < 0x40) {
    uVar8 = uVar13;
  }
  uVar13 = (uVar6 * 0xf + 500) / 1000;
  if (0xf < uVar13) {
    uVar13 = 0xf;
  }
  uVar14 = (uVar6 * 0x28 + 500) / 1000;
  if (0x1f < uVar14) {
    uVar14 = 0x1f;
  }
  _DAT_b8000000 =
       (uVar8 & 0x3f) << 0x11 |
       _DAT_b8000000 & 0xc0000000 | 0x40000000 | uVar4 | (uVar11 & 0xf) << 0x17 |
       (uVar11 & 0xf) << 0xd | (uVar13 & 0xf) << 9 | (uVar13 & 0xf) << 5 | uVar14;
  if (iVar2 == 2) {
    uVar4 = iVar9 + 10;
    if (599 < uVar6) {
      uVar4 = iVar9 + 0xc;
    }
  }
  else {
    uVar4 = uVar12 + 10;
    if (0x1f < uVar12 + 10) {
      uVar4 = 0x1f;
    }
  }
  iVar7 = 0xf;
  if (iVar3 == 0x20) {
    iVar7 = 8;
  }
  iVar5 = 0xc;
  if (iVar2 != 2) {
    iVar5 = iVar9 + 8;
  }
  _DAT_b8000004 =
       iVar5 << 0xc |
       iVar7 << 0x11 | (uVar4 & 0x1f) << 0x15 | _DAT_b8000004 & 0xc00000e0 | 0x80 | uVar10 << 0x1b |
       (uVar13 & 0xf) << 8 | 8;
  if (iVar2 == 2) {
    _DAT_b80000bc = 0;
    _DAT_b80000c0 = 0;
  }
  _DAT_b800000c = 2;
  if (iVar2 == 2) {
    _DAT_b8000008 = uVar10 << 4 | 3 | ((uVar6 * 0xf + 1000) / 2000 - 1) * 0x200 & 0xe00;
    _DAT_b800000c = 0x402;
    _DAT_b8000010 = 2;
  }
  else {
    _DAT_b8000008 = uVar10 << 4 | 0xe03;
    _DAT_b8000010 = 1;
  }
  iVar2 = FUN_9f002360();
  _DAT_b8000014 = 0x4138;
  if (iVar2 == 0) {
    _DAT_b8000014 = 0x40c3;
  }
  _DAT_b8000068 = 0x10;
  _DAT_b800002c = 0xfa5de83f;
  iVar2 = 0;
  iVar9 = 0;
  bVar1 = false;
  iVar7 = 0;
  do {
    FUN_9f001650(iVar7,iVar3);
    _DAT_b8000038 = 0xaaaaaaaa;
    _DAT_b8000034 = 0xaaaaaaaa;
    _DAT_b8000070 = 0x55555555;
    _DAT_b800006c = 0x55555555;
    _DAT_b8000040 = 0xaaaaaaaa;
    _DAT_b800003c = 0xaaaaaaaa;
    _DAT_b8000078 = 0x55555555;
    _DAT_b8000074 = 0x55555555;
    do {
    } while ((_DAT_b8000120 & 1) == 0);
    _DAT_b800011c = 0;
    if ((_DAT_b8000120 & 0x1ffff) >> 9 == 0) {
      if (bVar1) {
        iVar2 = iVar7;
      }
      else {
        iVar9 = iVar7;
      }
      bVar1 = true;
    }
    else if (bVar1) {
      if (iVar7 != 0) {
        iVar2 = iVar7 + -1;
      }
      goto LAB_9f001e48;
    }
    iVar7 = iVar7 + 1;
  } while (iVar7 != 0x3f);
  uVar10 = 8;
  if (bVar1) {
LAB_9f001e48:
    uVar10 = iVar2 + iVar9 + 1U >> 1;
  }
  FUN_9f001650(uVar10,iVar3);
  return;
}


