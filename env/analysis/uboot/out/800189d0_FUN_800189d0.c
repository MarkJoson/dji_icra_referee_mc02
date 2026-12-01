/* 800189d0 FUN_800189d0 */

char * FUN_800189d0(char *param_1)

{
  char cVar1;
  bool bVar2;
  char *pcVar3;
  undefined1 *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  char *pcVar8;
  int iVar9;
  char *pcVar10;
  undefined4 *puVar11;
  int iVar12;
  int iVar13;
  
  iVar6 = DAT_8002abb4;
  pcVar8 = (char *)0x0;
  bVar2 = false;
  iVar12 = DAT_8002abb4 + -0x4950;
  iVar13 = DAT_8002abb4 + -0x6e54;
  iVar5 = 0;
  do {
    pcVar3 = (char *)FUN_80022514(param_1,3);
    if (pcVar3 == (char *)0x0) {
      if (bVar2) {
        iVar6 = FUN_80022544(param_1);
        pcVar8 = (char *)FUN_800188b4(pcVar8,iVar5 + 1 + iVar6);
        FUN_80018630(pcVar8 + iVar5,param_1);
        while (puVar4 = (undefined1 *)FUN_80022514(pcVar8,10), puVar4 != (undefined1 *)0x0) {
          *puVar4 = 0x20;
        }
      }
      if (pcVar8 != (char *)0x0) {
        param_1 = pcVar8;
      }
      return param_1;
    }
    iVar9 = iVar5;
    if (pcVar3 != param_1) {
      iVar7 = (int)pcVar3 - (int)param_1;
      iVar9 = iVar5 + iVar7;
      pcVar8 = (char *)FUN_800188b4(pcVar8,iVar9);
      if (iVar7 != 0) {
        pcVar10 = pcVar8 + iVar5;
        do {
          cVar1 = *param_1;
          iVar7 = iVar7 + -1;
          *pcVar10 = cVar1;
          pcVar10 = pcVar10 + 1;
          if (cVar1 == '\0') break;
          param_1 = param_1 + 1;
        } while (iVar7 != 0);
      }
    }
    pcVar10 = pcVar3 + 1;
    puVar4 = (undefined1 *)FUN_80022514(pcVar10,3);
    *puVar4 = 0;
    iVar5 = FUN_800134dc(pcVar10);
    if (iVar5 == 0) {
      if (pcVar3[1] == '$') {
        cVar1 = pcVar3[2];
        *(undefined1 *)(iVar6 + -0x4950) = 0;
        if (cVar1 == '?') {
          FUN_800232a8(iVar12,iVar13,*DAT_8002ada0);
          iVar5 = iVar12;
          goto LAB_80018b94;
        }
      }
      else {
        for (puVar11 = *(undefined4 **)(DAT_8002abb4 + -0x4910); puVar11 != (undefined4 *)0x0;
            puVar11 = (undefined4 *)puVar11[4]) {
          iVar5 = FUN_80018654(*puVar11,pcVar10);
          if (iVar5 == 0) {
            iVar5 = puVar11[1];
            if (puVar11[1] != 0) goto LAB_80018b94;
            break;
          }
        }
      }
    }
    else {
LAB_80018b94:
      iVar7 = FUN_80022544(iVar5);
      pcVar8 = (char *)FUN_800188b4(pcVar8,iVar7 + iVar9 + 1);
      FUN_80018630(pcVar8 + iVar9,iVar5);
      iVar9 = iVar7 + iVar9;
    }
    *puVar4 = 3;
    param_1 = puVar4 + 1;
    bVar2 = true;
    iVar5 = iVar9;
  } while( true );
}


