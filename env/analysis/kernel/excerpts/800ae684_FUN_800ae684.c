/* 800ae684 FUN_800ae684 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_800ae684(char *param_1)

{
  bool bVar1;
  char cVar2;
  undefined *puVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  char cVar7;
  char *pcVar8;
  undefined4 *puVar9;
  char *pcVar10;
  
  if (*(int *)(param_1 + 0xb8) == 0) {
    if (*param_1 == '\x01') {
      puVar3 = &DAT_8031f8d8;
    }
    else if (*param_1 == '\x02') {
      puVar3 = &DAT_8031f7d0;
    }
    else {
      puVar3 = &DAT_8031f9e0;
    }
    *(undefined **)(param_1 + 0xb8) = puVar3;
  }
  if (*(int *)(param_1 + 0x14) == 0) {
    trap(0xc);
  }
  FUN_800671f0(&DAT_8031fb98);
  iVar4 = FUN_80150ca0(&DAT_80387b30,param_1,0,0,0xd0);
  if (-1 < iVar4) {
    *(int *)(param_1 + 0x3c) = iVar4;
    param_1[0x1a0] = '\0';
    param_1[0x1a1] = '\0';
    param_1[0x1a2] = '\0';
    param_1[0x1a3] = '\0';
    if (*(int *)(param_1 + 0x34) == 0) {
      *(undefined4 *)(param_1 + 0x34) = *(undefined4 *)(param_1 + 0x44);
    }
    uVar5 = *(uint *)(param_1 + 0x10);
    if (uVar5 == 0 || (uVar5 - 1 & uVar5) != 0) {
      param_1[0x24] = '\0';
      param_1[0x25] = '\0';
      param_1[0x26] = '\0';
      param_1[0x27] = '\0';
    }
    else {
      iVar6 = 0;
      if (uVar5 != 0) {
        iVar6 = 0x20 - LZCOUNT(-uVar5 & uVar5);
      }
      *(int *)(param_1 + 0x24) = iVar6 + -1;
    }
    uVar5 = *(uint *)(param_1 + 0x14);
    if (uVar5 == 0 || (uVar5 - 1 & uVar5) != 0) {
      param_1[0x28] = '\0';
      param_1[0x29] = '\0';
      param_1[0x2a] = '\0';
      param_1[0x2b] = '\0';
    }
    else {
      iVar6 = 0;
      if (uVar5 != 0) {
        iVar6 = 0x20 - LZCOUNT(-uVar5 & uVar5);
      }
      *(int *)(param_1 + 0x28) = iVar6 + -1;
    }
    *(int *)(param_1 + 0x2c) = (1 << (*(uint *)(param_1 + 0x24) & 0x1f)) + -1;
    *(int *)(param_1 + 0x30) = (1 << (*(uint *)(param_1 + 0x28) & 0x1f)) + -1;
    if ((((*(uint *)(param_1 + 4) & 0x2400) == 0x2400) &&
        (iVar6 = FUN_801a7a64(param_1), iVar6 != 0)) && (iVar6 != -0x7a)) {
      FUN_8027b198(&DAT_802e6e00,*(undefined4 *)(param_1 + 0x38));
    }
    *(undefined ***)(param_1 + 0x118) = &PTR_DAT_8031fb28;
    pcVar10 = param_1 + 0xe8;
    uVar5 = iVar4 << 1 | 0x5a00000;
    *(undefined ***)(param_1 + 400) = &PTR_DAT_8031fae8;
    *(uint *)(param_1 + 0x170) = uVar5;
    FUN_8010073c(pcVar10,s_mtd_d_802e6e2c,iVar4);
    FUN_801005c0(pcVar10,param_1);
    iVar6 = FUN_80102208(pcVar10);
    if (iVar6 == 0) {
      FUN_80101938(&PTR_DAT_8031fae8,*(undefined4 *)(param_1 + 0xe8),uVar5 + 1,0,s_mtd_dro_802e6e34,
                   iVar4);
      for (puVar9 = (undefined4 *)PTR_LOOP_8031fb7c;
          (undefined **)(puVar9 + -2) != &PTR_LOOP_8031fb74; puVar9 = (undefined4 *)*puVar9) {
        (*(code *)puVar9[-2])(param_1);
      }
      FUN_800670b8(&DAT_8031fb98);
      FUN_80099ac8(0);
      pcVar10 = *(char **)(param_1 + 0x38);
      pcVar8 = &DAT_802d215c;
      cVar7 = *pcVar10;
      do {
        cVar2 = *pcVar8;
        pcVar10 = pcVar10 + 1;
        pcVar8 = pcVar8 + 1;
        if (cVar2 != cVar7) goto LAB_800ae944;
        bVar1 = cVar7 != '\0';
        cVar7 = *pcVar10;
      } while (bVar1);
      cVar7 = cVar2;
LAB_800ae944:
      if (cVar7 != cVar2) {
        return 0;
      }
      if (_DAT_8036200c == 0) {
        FUN_8027b198(&DAT_802e6e3c,*(undefined4 *)(param_1 + 0x3c));
        _DAT_8036200c = *(uint *)(param_1 + 0x3c) | 0x1f00000;
        return 0;
      }
      return 0;
    }
    FUN_80151758(&DAT_80387b30,iVar4);
  }
  FUN_800670b8(&DAT_8031fb98);
  return 1;
}


