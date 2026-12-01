/* 800118e0 FUN_800118e0 */

undefined4 FUN_800118e0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  uint *in_zero;
  uint *puVar1;
  uint *puVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  uint *puVar8;
  uint uVar9;
  int iVar10;
  uint uVar11;
  code *pcVar12;
  int *in_k0;
  uint *puVar13;
  uint local_44;
  uint local_40;
  uint local_3c;
  
  iVar7 = *in_k0;
  if (param_3 < 2) {
    puVar1 = (uint *)0x80200000;
  }
  else {
    puVar1 = (uint *)FUN_80022c74(*(undefined4 *)(param_4 + 4),0,0x10);
    if (param_3 != 2) {
      puVar2 = (uint *)FUN_80022c74(*(undefined4 *)(param_4 + 8),0,0x10);
      goto LAB_80011990;
    }
  }
  puVar2 = (uint *)(*(int *)(iVar7 + 0x1c) + 0x7fbfffff);
LAB_80011990:
  if (puVar1 < puVar2) {
    iVar7 = *(int *)(iVar7 + 0x1c);
    if ((puVar1 < (uint *)0x80200000) || ((uint *)(iVar7 + 0x7fbfffff) < puVar2)) {
      FUN_8001730c(DAT_8002abbc + 0x73e8,0x80200000,iVar7 + 0x7fbfffff);
      return 1;
    }
    FUN_8001729c(DAT_8002abbc + 0x7428,puVar1,puVar2);
    uVar9 = (uint)((int)puVar2 - (int)puVar1) >> 2;
    uVar11 = uVar9 + 1;
    iVar7 = 1;
    puVar2 = (uint *)(DAT_8002abbc + 0x42a8);
    puVar13 = (uint *)(DAT_8002abbc + 0x42c8);
    iVar10 = DAT_8002abbc + 0x745c;
    while (iVar3 = FUN_8001743c(), iVar3 == 0) {
      FUN_8001729c(DAT_8002abbc + 0x744c,iVar7);
      iVar7 = iVar7 + 1;
      for (puVar8 = puVar2; puVar8 != puVar13; puVar8 = puVar8 + 1) {
        for (uVar6 = *puVar8; uVar6 != 0; uVar6 = uVar6 << 1) {
          *puVar1 = uVar6;
          uVar4 = ~uVar6;
          *in_zero = uVar4;
          if (*puVar1 != uVar6) {
            FUN_8001730c(iVar10,uVar6);
          }
          *puVar1 = uVar4;
          *in_zero = uVar6;
          if (*puVar1 != uVar4) {
            FUN_8001730c(iVar10,uVar4);
          }
        }
      }
      local_44 = 0xaaaaaaaa;
      for (uVar6 = 1; (uVar9 & uVar6) != 0; uVar6 = uVar6 << 1) {
        puVar1[uVar6] = 0xaaaaaaaa;
      }
      *puVar1 = 0x55555555;
      for (uVar6 = 1; uVar4 = local_44, (uVar9 & uVar6) != 0; uVar6 = uVar6 << 1) {
        uVar5 = puVar1[uVar6];
        if (uVar5 != 0xaaaaaaaa) {
          FUN_80017250(DAT_8002abb4 + -0x7a50);
          iVar10 = uVar6 << 2;
          iVar7 = DAT_8002abbc + 0x748c;
          goto LAB_80011ea0;
        }
      }
      *puVar1 = 0xaaaaaaaa;
      for (local_40 = 1; (uVar9 & local_40) != 0; local_40 = local_40 << 1) {
        puVar1[local_40] = 0x55555555;
        for (local_3c = 1; (uVar9 & local_3c) != 0; local_3c = local_3c << 1) {
          uVar5 = puVar1[local_3c];
          if ((uVar5 != 0xaaaaaaaa) && (local_3c != local_40)) {
            FUN_80017250(DAT_8002abb4 + -0x7a50);
            iVar10 = local_3c << 2;
            iVar7 = DAT_8002abbc + 0x74d0;
            goto LAB_80011ea0;
          }
        }
        puVar1[local_40] = 0xaaaaaaaa;
      }
      local_44 = 1;
      for (local_3c = 0; local_3c < uVar11; local_3c = local_3c + 1) {
        puVar1[local_3c] = local_44;
        local_44 = local_44 + 1;
      }
      local_44 = 1;
      for (local_3c = 0; local_3c < uVar11; local_3c = local_3c + 1) {
        uVar5 = puVar1[local_3c];
        if (uVar5 != local_44) {
          FUN_80017250(DAT_8002abb4 + -0x7a50);
          iVar10 = local_3c << 2;
          iVar7 = DAT_8002abbc + 0x7520;
          uVar4 = local_44;
          goto LAB_80011ea0;
        }
        puVar1[local_3c] = ~local_44;
        local_44 = local_44 + 1;
      }
      local_44 = 1;
      for (local_3c = 0; local_3c < uVar11; local_3c = local_3c + 1) {
        uVar4 = ~local_44;
        uVar5 = puVar1[local_3c];
        if (uVar5 != uVar4) {
          FUN_80017250(DAT_8002abb4 + -0x7a50);
          iVar10 = local_3c << 2;
          iVar7 = DAT_8002abbc + 0x755c;
LAB_80011ea0:
          FUN_8001730c(iVar7,(int)puVar1 + iVar10,uVar4,uVar5);
          return 1;
        }
        puVar1[local_3c] = 0;
        local_44 = local_44 + 1;
      }
    }
    iVar7 = 10;
    pcVar12 = (code *)PTR_FUN_8002ac1c;
  }
  else {
    iVar7 = DAT_8002abbc + 0x73b8;
    pcVar12 = (code *)PTR_FUN_8002abf8;
  }
  (*pcVar12)(iVar7);
  return 1;
}


