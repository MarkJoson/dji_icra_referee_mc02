/* 80012e00 FUN_80012e00 */

undefined4 FUN_80012e00(undefined4 param_1,int param_2,int param_3)

{
  char *pcVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  undefined1 uVar6;
  uint uVar5;
  undefined4 uVar7;
  char cVar8;
  char *pcVar9;
  char *pcVar10;
  uint uVar11;
  char *pcVar12;
  int iVar13;
  int iVar14;
  int *piVar15;
  int *in_k0;
  char *local_38 [2];
  int *local_30;
  
  iVar14 = *in_k0;
  pcVar1 = (char *)FUN_80017ba0(0);
  if (pcVar1 == (char *)0x0) {
    return 1;
  }
  pcVar10 = *(char **)(param_3 + 4);
  pcVar12 = (char *)0x0;
  iVar2 = -1;
  pcVar9 = pcVar1;
  while (*pcVar9 != '\0') {
    for (pcVar12 = pcVar9; *pcVar12 != '\0'; pcVar12 = pcVar12 + 1) {
    }
    iVar2 = FUN_80012a1c(pcVar10,(int)pcVar9 - (int)pcVar1);
    if (-1 < iVar2) goto LAB_80012ecc;
    pcVar9 = pcVar12 + 1;
  }
  if (-1 < iVar2) {
LAB_80012ecc:
    iVar2 = FUN_800129f0(pcVar10,DAT_8002abbc + 0x7970);
    uVar7 = 0;
    if (iVar2 == 0) {
LAB_80012f68:
      if (param_2 < 3) {
        iVar14 = DAT_8002abbc + 0x7994;
        goto LAB_80012f7c;
      }
      iVar2 = FUN_80017510(uVar7,*(undefined4 *)(param_3 + 8));
      if (iVar2 < 0) {
        return 1;
      }
      uVar7 = *(undefined4 *)(param_3 + 4);
    }
    else {
      iVar2 = FUN_800129f0(pcVar10,DAT_8002abbc + 0x7978);
      uVar7 = 1;
      if (iVar2 == 0) goto LAB_80012f68;
      iVar2 = FUN_800129f0(pcVar10,DAT_8002abbc + 0x7980);
      uVar7 = 2;
      if (iVar2 == 0) goto LAB_80012f68;
      uVar7 = *(undefined4 *)(param_3 + 4);
    }
    iVar2 = FUN_800129f0(uVar7,DAT_8002abbc + 0x7988);
    if (iVar2 == 0) {
      iVar2 = FUN_80022c74(*(undefined4 *)(param_3 + 8),0,10);
      local_30 = (int *)(DAT_8002abbc + 0x42d0);
      piVar15 = (int *)(DAT_8002abbc + 0x4300);
      piVar3 = local_30;
      do {
        if (piVar3 == piVar15) {
          FUN_8001730c(DAT_8002abbc + 0x7a28,iVar2);
          iVar2 = DAT_8002abbc;
          iVar14 = DAT_8002abb4;
          iVar13 = DAT_8002abbc + 0x79a8;
          for (piVar3 = local_30; piVar3 != piVar15; piVar3 = piVar3 + 1) {
            iVar4 = iVar2 + 0x7964;
            if (*piVar3 != in_k0[2]) {
              iVar4 = iVar14 + -0x7b54;
            }
            FUN_8001729c(iVar13,*piVar3,iVar4);
          }
          FUN_8001729c(DAT_8002abb4 + -0x7a50);
          return 1;
        }
        iVar13 = *piVar3;
        piVar3 = piVar3 + 1;
      } while (iVar2 != iVar13);
      FUN_8001729c(DAT_8002abbc + 0x79f8,iVar2);
      FUN_8001e5dc(50000);
      in_k0[2] = iVar2;
      FUN_80021b50();
      FUN_8001e5dc(50000);
      do {
        iVar2 = FUN_800171a4();
      } while (iVar2 != 0xd);
      cVar8 = pcVar12[1];
    }
    else {
      cVar8 = pcVar12[1];
    }
    if (cVar8 == '\0') {
      if (pcVar1 < pcVar9) {
        pcVar9 = pcVar9 + -1;
      }
      else {
        *pcVar9 = '\0';
      }
      pcVar9[1] = '\0';
    }
    else {
      pcVar12 = pcVar12 + 1;
      while( true ) {
        cVar8 = *pcVar12;
        *pcVar9 = cVar8;
        if ((cVar8 == '\0') && (pcVar12[1] == '\0')) break;
        pcVar9 = pcVar9 + 1;
        pcVar12 = pcVar12 + 1;
      }
      pcVar9[1] = '\0';
    }
  }
  if ((param_2 < 3) || (*(int *)(param_3 + 8) == 0)) {
    FUN_80017b50();
    return 0;
  }
  pcVar9 = pcVar1;
  while( true ) {
    for (; *pcVar9 != '\0'; pcVar9 = pcVar9 + 1) {
    }
    if (pcVar9[1] == '\0') break;
    pcVar9 = pcVar9 + 1;
  }
  pcVar9 = pcVar9 + (pcVar1 < pcVar9);
  iVar2 = FUN_80022544(pcVar10);
  iVar2 = iVar2 + 2;
  iVar13 = 2;
  do {
    iVar4 = FUN_80022544(*(undefined4 *)(param_3 + iVar13 * 4));
    iVar13 = iVar13 + 1;
    iVar2 = iVar2 + 1 + iVar4;
  } while (iVar13 != param_2);
  if (iVar2 <= (int)(pcVar1 + (0xfffc - (int)pcVar9))) {
    while( true ) {
      cVar8 = *pcVar10;
      *pcVar9 = cVar8;
      if (cVar8 == '\0') break;
      pcVar9 = pcVar9 + 1;
      pcVar10 = pcVar10 + 1;
    }
    iVar2 = 2;
    iVar13 = 8;
    do {
      pcVar1 = *(char **)(param_3 + iVar13);
      cVar8 = '=';
      if (iVar2 != 2) {
        cVar8 = ' ';
      }
      *pcVar9 = cVar8;
      do {
        pcVar12 = pcVar9;
        pcVar9 = pcVar12 + 1;
        cVar8 = *pcVar1;
        *pcVar9 = cVar8;
        pcVar1 = pcVar1 + 1;
      } while (cVar8 != '\0');
      iVar2 = iVar2 + 1;
      iVar13 = iVar2 * 4;
    } while (iVar2 != param_2);
    pcVar12[2] = '\0';
    FUN_80017b50();
    iVar2 = FUN_800129f0(*(undefined4 *)(param_3 + 4),DAT_8002abbc + 0x79dc);
    if (iVar2 == 0) {
      pcVar1 = *(char **)(param_3 + 8);
      iVar2 = 0;
      do {
        if (pcVar1 == (char *)0x0) {
          uVar6 = 0;
        }
        else {
          uVar6 = FUN_80022c74(pcVar1,local_38,0x10);
        }
        *(undefined1 *)(iVar14 + iVar2 + 8) = uVar6;
        if (pcVar1 != (char *)0x0) {
          pcVar1 = local_38[0] + (*local_38[0] != '\0');
        }
        iVar2 = iVar2 + 1;
      } while (iVar2 != 6);
      return 0;
    }
    iVar2 = FUN_800129f0(*(undefined4 *)(param_3 + 4),DAT_8002abbc + 0x79e4);
    if (iVar2 == 0) {
      pcVar1 = *(char **)(param_3 + 8);
      *(undefined4 *)(iVar14 + 4) = 0;
      iVar2 = 4;
      uVar11 = 0;
      do {
        if (pcVar1 == (char *)0x0) {
          uVar5 = 0;
        }
        else {
          uVar5 = FUN_80022c74(pcVar1,local_38,10);
        }
        uVar11 = uVar5 & 0xff | uVar11 << 8;
        if (pcVar1 != (char *)0x0) {
          pcVar1 = local_38[0] + (*local_38[0] != '\0');
        }
        iVar2 = iVar2 + -1;
      } while (iVar2 != 0);
      *(uint *)(iVar14 + 4) = uVar11;
      return 0;
    }
    iVar14 = FUN_800129f0(*(undefined4 *)(param_3 + 4),DAT_8002abbc + 0x79ec);
    if (iVar14 == 0) {
      uVar7 = FUN_80022c74(*(undefined4 *)(param_3 + 8),0,0x10);
      *(undefined4 *)PTR_DAT_8002abfc = uVar7;
      return 0;
    }
    return 0;
  }
  iVar14 = DAT_8002abbc + 0x79b8;
LAB_80012f7c:
  FUN_8001730c(iVar14,pcVar10);
  return 1;
}


