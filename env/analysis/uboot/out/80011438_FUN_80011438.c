/* 80011438 FUN_80011438 */

undefined4 FUN_80011438(int param_1,undefined4 param_2,int param_3,int param_4)

{
  bool bVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  undefined4 uVar7;
  uint uVar8;
  uint *puVar9;
  uint uVar10;
  uint unaff_s0;
  char *pcVar11;
  code *pcVar12;
  char *local_28 [2];
  
  if (param_3 < 2) goto LAB_80011480;
  iVar2 = FUN_80011200(*(undefined4 *)(param_4 + 4),DAT_8002abbc + 0x71c0);
  if (iVar2 == 0) {
LAB_800116e8:
    FUN_8001729c(DAT_8002abbc + 0x71c4,1);
    iVar4 = 0;
    iVar2 = *(ushort *)(DAT_8002ac0c + 0x1a) - 1;
    goto LAB_80011710;
  }
  pcVar11 = *(char **)(param_4 + 4);
  puVar3 = (undefined1 *)FUN_80022514(pcVar11,0x3a);
  if (puVar3 == (undefined1 *)0x0) {
    if (param_3 != 3) {
LAB_80011480:
      pcVar12 = (code *)PTR_FUN_8002abec;
      goto LAB_80011884;
    }
    iVar2 = FUN_80011200(*(undefined4 *)(param_4 + 4),DAT_8002abbc + 0x7218);
    pcVar11 = *(char **)(param_4 + 8);
    if (iVar2 == 0) {
      iVar2 = FUN_80022c74(pcVar11,0,0x10);
      if (iVar2 != 1) {
        FUN_8001730c(DAT_8002abbc + 0x7220,1);
        return 1;
      }
      goto LAB_800116e8;
    }
    pcVar6 = *(char **)(param_4 + 4);
    uVar8 = FUN_80022c74(pcVar6,local_28,0x10);
    iVar2 = -1;
    if ((local_28[0] != pcVar6) && (*local_28[0] == '\0')) {
      if (pcVar11 == (char *)0x0) {
        bVar1 = false;
      }
      else {
        bVar1 = false;
        if (*pcVar11 == '+') {
          pcVar11 = pcVar11 + 1;
          bVar1 = true;
        }
      }
      unaff_s0 = FUN_80022c74(pcVar11,local_28,0x10);
      iVar2 = -1;
      if (((local_28[0] != pcVar11) && (*local_28[0] == '\0')) && (iVar2 = 1, bVar1)) {
        unaff_s0 = unaff_s0 + (uVar8 - 1);
        puVar9 = (uint *)(DAT_8002ac0c + 0x20);
        iVar2 = 0;
        bVar1 = false;
        while (iVar2 < (int)(uint)*(ushort *)(DAT_8002ac0c + 0x1a)) {
          if (bVar1) {
            iVar2 = 1;
            goto LAB_80011870;
          }
          if (iVar2 == *(ushort *)(DAT_8002ac0c + 0x1a) - 1) {
            uVar10 = *(int *)(DAT_8002ac0c + 0x20) + *(int *)(DAT_8002ac0c + 0xc);
          }
          else {
            uVar10 = puVar9[1];
          }
          uVar10 = uVar10 - 1;
          iVar2 = iVar2 + 1;
          if ((unaff_s0 <= uVar10) && (*puVar9 <= unaff_s0)) {
            if (unaff_s0 < uVar10) {
              unaff_s0 = uVar10;
            }
            bVar1 = true;
          }
          puVar9 = puVar9 + 1;
        }
        iVar2 = 1;
        if (!bVar1) {
          FUN_8001730c(DAT_8002abbc + 0x7248,unaff_s0);
          iVar2 = -1;
        }
      }
    }
LAB_80011870:
    if (iVar2 != -1) {
      if (uVar8 < unaff_s0) {
        uVar7 = FUN_8001122c(uVar8,unaff_s0);
        return uVar7;
      }
      goto LAB_80011480;
    }
    param_1 = DAT_8002abbc + 0x7270;
  }
  else {
    *puVar3 = 0;
    iVar4 = FUN_80022c74(pcVar11,local_28,10);
    iVar2 = DAT_8002ac0c;
    if (((local_28[0] == pcVar11) || (*local_28[0] != '\0')) ||
       ((iVar4 != 1 || (pcVar11 = puVar3 + 1, *(int *)(DAT_8002ac0c + 8) == 0xffffff)))) {
LAB_80011510:
      iVar4 = 0;
      iVar5 = -1;
      iVar2 = 0;
    }
    else {
      pcVar6 = (char *)FUN_80022514(pcVar11,0x2d);
      if (pcVar6 != (char *)0x0) {
        *pcVar6 = '\0';
        pcVar6 = pcVar6 + 1;
      }
      iVar4 = FUN_80022c74(pcVar11,local_28,10);
      if (((local_28[0] == pcVar11) || (*local_28[0] != '\0')) ||
         ((int)(uint)*(ushort *)(iVar2 + 0x1a) <= iVar4)) goto LAB_80011510;
      if (pcVar6 == (char *)0x0) {
        iVar5 = 1;
        iVar2 = iVar4;
      }
      else {
        iVar2 = FUN_80022c74(pcVar6,local_28,10);
        if (((local_28[0] == pcVar6) || (*local_28[0] != '\0')) ||
           ((iVar2 < iVar4 || ((int)(uint)*(ushort *)(DAT_8002ac0c + 0x1a) <= iVar2))))
        goto LAB_80011510;
        iVar5 = 1;
      }
    }
    if (iVar5 != -1) {
      FUN_8001729c(DAT_8002abbc + 0x71f0,iVar4,iVar2,1);
LAB_80011710:
      uVar7 = FUN_8001fed8(DAT_8002ac0c,iVar4,iVar2);
      return uVar7;
    }
    param_1 = DAT_8002abbc + 0x71dc;
  }
  pcVar12 = (code *)PTR_FUN_8002abf8;
LAB_80011884:
  (*pcVar12)(param_1);
  return 1;
}


