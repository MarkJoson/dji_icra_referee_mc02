/* 80334b38 FUN_80334b38 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80334b38(undefined4 *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint *puVar3;
  undefined1 *puVar4;
  undefined *puVar5;
  uint uVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint *puVar10;
  uint uVar11;
  int *piVar12;
  
  FUN_8034519c();
  FUN_80329670();
  FUN_80335b18();
  FUN_80346308();
  FUN_80329a28();
  FUN_80334ad0(0x60000,0x327000,1);
  FUN_80334ad0(0x327000,0x360000,4);
  FUN_8027b198(&DAT_802d389c);
  FUN_8033472c();
  if (s_mtdparts_spi0_0_128k_u_boot__64k_80355838[0] != '\0') {
    FUN_8023c6e4(&DAT_80356838,s_set_mode__802d6fb8 + 0x10,0x1000);
    FUN_8023c6e4(&DAT_80356838,s_mtdparts_spi0_0_128k_u_boot__64k_80355838,0x1000);
  }
  FUN_8023c788(&DAT_8034f714,&DAT_80356838,0x1000);
  FUN_8023c788(&DAT_80357838,&DAT_8034f714,0x1000);
  *param_1 = &DAT_80357838;
  FUN_8032751c();
  if (DAT_80355830 != 0) {
    FUN_8027b198(&DAT_802d38bc);
    FUN_8033472c();
  }
  if ((_DAT_803861b8 == 0) || (_DAT_803861b4 <= _DAT_803861b8)) {
LAB_80334cec:
    _DAT_803861b8 = 0;
    _DAT_803861b4 = 0;
    uVar1 = 0;
  }
  else {
    if ((_DAT_803861b8 & 0xfff) != 0) {
      puVar5 = &DAT_802d38e0;
LAB_80334cbc:
      FUN_8027b198(puVar5);
      goto LAB_80334cec;
    }
    if (-1 < (int)_DAT_803861b8) {
      puVar5 = &DAT_802d3908;
      goto LAB_80334cbc;
    }
    _DAT_8036200c = 0x100000;
    uVar1 = _DAT_803861b4 + 0x80000fff >> 0xc;
  }
  if (uVar1 < 0x38f) {
    uVar1 = 0x38e;
  }
  uVar8 = 0xffffffff;
  puVar4 = &DAT_80382414;
  _DAT_80387a3c = 0;
  uVar11 = 0xffffffff;
  for (iVar7 = 0; iVar7 < _DAT_80382414; iVar7 = iVar7 + 1) {
    if (*(int *)(puVar4 + 0xc) == 1) {
      uVar9 = (uint)(*(int *)(puVar4 + 4) + *(int *)(puVar4 + 8)) >> 0xc;
      uVar6 = *(int *)(puVar4 + 4) + 0xfffU >> 0xc;
      if (_DAT_80387a3c < uVar9) {
        _DAT_80387a3c = uVar9;
      }
      if (uVar6 < uVar8) {
        uVar8 = uVar6;
      }
      if (((uVar1 < uVar9) && (uVar6 < uVar11)) && (uVar11 = uVar6, uVar6 < uVar1)) {
        uVar11 = uVar1;
      }
    }
    puVar4 = puVar4 + 0xc;
  }
  _DAT_80387a5c = uVar8;
  if (_DAT_80387a3c <= uVar8) {
    FUN_8027adb0(s_Incorrect_memory_mapping_____802d3928);
  }
  if (uVar8 != 0) {
    FUN_8027b198(&DAT_802d3948,uVar8 << 5);
  }
  _DAT_80387a44 = _DAT_80387a3c;
  _DAT_80387a5c = 0;
  if (0x20000 < _DAT_80387a3c) {
    _DAT_80387a3c = 0x20000;
  }
  uVar2 = FUN_8033b00c(&DAT_803109b0,uVar11,0,_DAT_80387a3c);
  piVar12 = (int *)&DAT_80382418;
  for (iVar7 = 0; iVar7 < _DAT_80382414; iVar7 = iVar7 + 1) {
    uVar6 = *piVar12 + 0xfffU >> 0xc;
    uVar8 = (uint)(*piVar12 + piVar12[1]) >> 0xc;
    if (uVar6 < _DAT_80387a5c) {
      uVar6 = _DAT_80387a5c;
    }
    if (uVar6 < uVar8) {
      if (_DAT_80387a3c < uVar8) {
        uVar8 = _DAT_80387a3c;
      }
      if (uVar6 < uVar8) {
        FUN_8034df4c(uVar6 << 0xc,(uVar8 - uVar6) * 0x1000,0);
      }
    }
    piVar12 = piVar12 + 3;
  }
  piVar12 = (int *)&DAT_80382418;
  for (iVar7 = 0; iVar7 < _DAT_80382414; iVar7 = iVar7 + 1) {
    if (piVar12[2] == 1) {
      uVar8 = *piVar12 + 0xfffU >> 0xc;
      if (uVar8 < _DAT_80387a3c) {
        uVar6 = (uint)(piVar12[1] + *piVar12) >> 0xc;
        if (uVar8 < uVar1) {
          uVar8 = uVar1;
        }
        uVar9 = _DAT_80387a3c;
        if (uVar6 <= _DAT_80387a3c) {
          uVar9 = uVar6;
        }
        if (uVar8 < uVar9) {
          FUN_8033b1e4(uVar8 << 0xc,(uVar9 - uVar8) * 0x1000);
        }
      }
    }
    piVar12 = piVar12 + 3;
  }
  FUN_8033b234(uVar11 << 0xc,uVar2,0);
  iVar7 = _DAT_803861b4 - _DAT_803861b8;
  if (iVar7 == 0) {
    puVar5 = &DAT_802d397c;
  }
  else {
    if (_DAT_803861b4 + 0x80000000 <= _DAT_80387a3c << 0xc) {
      FUN_8033b234(_DAT_803861b8 + 0x80000000,iVar7,0);
      _DAT_803861b0 = 1;
      FUN_8027b198(&DAT_802d39c0,_DAT_803861b8,iVar7);
      goto LAB_80334fc4;
    }
    puVar5 = &DAT_802d3998;
  }
  FUN_8027b198(puVar5);
  FUN_8027b198(s___disabling_initrd_802d39ec);
  _DAT_803861b8 = 0;
  _DAT_803861b4 = 0;
LAB_80334fc4:
  FUN_80335ce8();
  DAT_80317264 = 0x60000;
  DAT_80317268 = 0x290a37;
  DAT_803174fc = 0x290a38;
  DAT_80317500 = 0x326de3;
  puVar10 = (uint *)&DAT_80382418;
  for (iVar7 = 0; iVar7 < _DAT_80382414; iVar7 = iVar7 + 1) {
    uVar1 = *puVar10;
    if (uVar1 < 0x20000000) {
      uVar8 = (uVar1 + puVar10[1]) - 1;
      uVar11 = 0x1fffffff;
      if (uVar8 < 0x20000000) {
        uVar11 = uVar8;
      }
      puVar3 = (uint *)FUN_8033b258(0x1c,0x20,0x1000000);
      if ((puVar10[2] - 1 < 4) && ((1 << (puVar10[2] - 1 & 0x1f) & 0xbU) != 0)) {
        puVar3[2] = (uint)s_System_RAM_802d3a04;
      }
      else {
        puVar3[2] = (uint)s_reserved_802d3a10;
      }
      *puVar3 = uVar1;
      puVar3[1] = uVar11;
      puVar3[3] = 0x80000200;
      FUN_801feae4(&DAT_8031b6f4,puVar3);
      FUN_801feae4(puVar3,&DAT_80317264);
      FUN_801feae4(puVar3,&DAT_803174fc);
    }
    puVar10 = puVar10 + 3;
  }
  FUN_80346b18();
  return;
}


