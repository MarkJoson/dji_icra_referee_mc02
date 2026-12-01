/* 8001c1f8 FUN_8001c1f8 */

uint FUN_8001c1f8(char *param_1,undefined4 param_2)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  char *pcVar7;
  int iVar8;
  char *pcVar9;
  char *pcVar10;
  int iVar11;
  int iVar12;
  char *pcVar13;
  char *pcVar14;
  undefined1 *puVar15;
  int iVar16;
  int iVar17;
  int iVar18;
  char *pcVar19;
  int iVar20;
  char cVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  code *pcVar25;
  undefined1 local_c98 [1024];
  char local_898 [1023];
  char local_499 [1021];
  undefined4 auStack_9c [19];
  char *local_50;
  char *local_4c;
  int local_48;
  int local_44;
  char *local_40;
  int local_3c;
  int local_38;
  int local_34;
  undefined1 *local_30;
  
  FUN_800174f8();
  uVar3 = 0xffffffff;
  if (param_1 != (char *)0x0) {
    if (*param_1 == '\0') {
      uVar3 = 0xffffffff;
    }
    else {
      uVar3 = FUN_80022544(param_1);
      if (uVar3 < 0x400) {
        pcVar14 = local_499;
        do {
          pcVar14 = pcVar14 + 1;
          cVar21 = *param_1;
          param_1 = param_1 + 1;
          *pcVar14 = cVar21;
          iVar2 = DAT_8002abb4;
        } while (cVar21 != '\0');
        iVar22 = 0;
        uVar3 = 1;
        iVar23 = DAT_8002abb4 + -0x6d94;
        iVar24 = DAT_8002abb4 + -0x7a50;
        pcVar14 = local_499 + 1;
LAB_8001c2d0:
        do {
          if (*pcVar14 == '\0') {
            if (iVar22 == 0) {
              return uVar3;
            }
            return 0xffffffff;
          }
          bVar1 = false;
          pcVar7 = pcVar14;
LAB_8001c2ec:
          cVar21 = *pcVar7;
          if (cVar21 != '\0') {
            pcVar9 = pcVar7 + 1;
            if (cVar21 == '\'') {
              if (pcVar7[-1] != '\\') {
                bVar1 = (bool)(bVar1 ^ 1);
              }
            }
            else {
              if (!bVar1) {
                if (cVar21 == ';') {
                  if (pcVar7 == pcVar14) {
                    pcVar7 = pcVar9;
                  }
                  else {
                    if (pcVar7[-1] != '\\') {
                      *pcVar7 = '\0';
                      goto LAB_8001c350;
                    }
                    pcVar7 = pcVar9;
                  }
                }
                else {
                  pcVar7 = pcVar9;
                }
                goto LAB_8001c2ec;
              }
              bVar1 = true;
            }
            pcVar7 = pcVar9;
            goto LAB_8001c2ec;
          }
          pcVar9 = pcVar7;
LAB_8001c350:
          local_50 = pcVar14;
          iVar4 = FUN_80022544(pcVar14);
          iVar11 = 0;
          iVar8 = 0x400;
          pcVar14 = (char *)0x0;
          pcVar7 = local_898;
          iVar18 = 3;
          iVar17 = 0x27;
          iVar12 = 0x5c;
          puVar15 = local_c98;
          pcVar10 = local_50;
          iVar5 = 0;
          pcVar19 = pcVar7;
          while (iVar4 != 0) {
            pcVar13 = pcVar10 + 1;
            if (iVar8 == 0) goto LAB_8001c57c;
            cVar21 = *pcVar10;
            iVar20 = (int)cVar21;
            iVar16 = iVar4 + -1;
            if (iVar11 == iVar18) {
              if (iVar20 == iVar17) {
                if (iVar5 != iVar12) {
                  iVar11 = 0;
                  goto LAB_8001c564;
                }
                *pcVar19 = cVar21;
              }
              else {
                *pcVar19 = cVar21;
              }
              iVar8 = iVar8 + -1;
              pcVar19 = pcVar19 + 1;
              goto LAB_8001c564;
            }
            if (iVar20 == iVar12) {
              if (iVar5 == iVar12) {
                iVar20 = 0x5c;
              }
              else {
                bVar1 = iVar16 == 0;
                iVar16 = iVar4 + -2;
                if (bVar1) {
                  *pcVar19 = '\0';
                  goto LAB_8001c57c;
                }
                pcVar13 = pcVar10 + 2;
                iVar5 = 0x5c;
                iVar20 = (int)pcVar10[1];
              }
            }
            cVar21 = (char)iVar20;
            if (iVar11 == 1) {
              if ((iVar20 == 0x28) || (iVar20 == 0x7b)) {
                iVar11 = 2;
                pcVar14 = pcVar13;
              }
              else {
                *pcVar19 = '$';
                if (iVar8 != 1) {
                  pcVar19[1] = cVar21;
                  iVar8 = iVar8 + -2;
                  pcVar19 = pcVar19 + 2;
                  goto LAB_8001c560;
                }
                pcVar19 = pcVar19 + 1;
                iVar11 = 0;
                iVar8 = 0;
              }
LAB_8001c564:
              pcVar10 = pcVar13;
              iVar4 = iVar16;
            }
            else {
              pcVar10 = pcVar13;
              iVar4 = iVar16;
              if (iVar11 != 2) {
                iVar11 = 3;
                if (iVar20 == iVar17) {
LAB_8001c408:
                  if (iVar5 != iVar12) goto LAB_8001c568;
                  *pcVar19 = cVar21;
                }
                else {
                  if (iVar20 == 0x24) {
                    iVar11 = 1;
                    goto LAB_8001c408;
                  }
                  *pcVar19 = cVar21;
                }
                pcVar19 = pcVar19 + 1;
                iVar8 = iVar8 + -1;
LAB_8001c560:
                iVar11 = 0;
                goto LAB_8001c564;
              }
              if ((iVar20 == 0x29) || (iVar20 == 0x7d)) {
                pcVar10 = pcVar13 + (-1 - (int)pcVar14);
                for (iVar5 = 0; iVar5 < (int)pcVar10; iVar5 = iVar5 + 1) {
                  puVar15[iVar5] = pcVar14[iVar5];
                }
                if ((int)pcVar10 < 0) {
                  pcVar10 = (char *)0x0;
                }
                puVar15[(int)pcVar10] = 0;
                local_50 = pcVar13;
                local_4c = pcVar14;
                local_48 = iVar8;
                local_44 = iVar16;
                local_40 = pcVar7;
                local_3c = iVar18;
                local_38 = iVar17;
                local_34 = iVar12;
                local_30 = puVar15;
                pcVar6 = (char *)FUN_800134dc(puVar15);
                puVar15 = local_30;
                iVar12 = local_34;
                iVar17 = local_38;
                iVar18 = local_3c;
                pcVar7 = local_40;
                iVar16 = local_44;
                pcVar14 = local_4c;
                pcVar13 = local_50;
                iVar8 = local_48;
                if (pcVar6 == (char *)0x0) goto LAB_8001c560;
                while( true ) {
                  cVar21 = *pcVar6;
                  iVar11 = 0;
                  if (cVar21 == '\0') break;
                  pcVar10 = pcVar13;
                  iVar4 = iVar16;
                  if (iVar8 == 0) goto LAB_8001c568;
                  pcVar6 = pcVar6 + 1;
                  *pcVar19 = cVar21;
                  iVar8 = iVar8 + -1;
                  pcVar19 = pcVar19 + 1;
                }
                goto LAB_8001c564;
              }
            }
LAB_8001c568:
            iVar5 = iVar20;
          }
          if (iVar8 != 0) {
            *pcVar19 = '\0';
          }
LAB_8001c57c:
          iVar18 = 0;
          do {
            while( true ) {
              for (; cVar21 = *pcVar7, cVar21 == ' '; pcVar7 = pcVar7 + 1) {
              }
              if (cVar21 != '\t') break;
              pcVar7 = pcVar7 + 1;
            }
            pcVar14 = pcVar9;
            if (cVar21 == '\0') {
              auStack_9c[iVar18 + 1] = 0;
              iVar17 = iVar18;
              if (iVar18 == 0) goto LAB_8001c6d8;
              goto LAB_8001c624;
            }
            iVar17 = iVar18 + 1;
            auStack_9c[iVar17] = pcVar7;
            pcVar10 = pcVar7;
            while( true ) {
              cVar21 = *pcVar10;
              if (cVar21 == '\0') {
                auStack_9c[iVar18 + 2] = 0;
                goto LAB_8001c624;
              }
              pcVar7 = pcVar10 + 1;
              if ((cVar21 == ' ') || (cVar21 == '\t')) break;
              pcVar10 = pcVar7;
            }
            *pcVar10 = '\0';
            iVar18 = iVar17;
          } while (iVar17 != 0x10);
          FUN_8001730c(iVar2 + -0x6bb0,0x10);
LAB_8001c624:
          iVar18 = FUN_80016ab4(auStack_9c[1]);
          if (iVar18 == 0) {
            FUN_8001730c(iVar23,auStack_9c[1]);
            iVar18 = iVar24;
            pcVar25 = (code *)PTR_FUN_8002abb8;
LAB_8001c678:
            (*pcVar25)(iVar18);
LAB_8001c6d8:
            iVar22 = -1;
            goto LAB_8001c2d0;
          }
          if (*(int *)(iVar18 + 4) < iVar17) {
            pcVar25 = (code *)PTR_FUN_8002abec;
            goto LAB_8001c678;
          }
          iVar17 = (**(code **)(iVar18 + 0xc))(iVar18,param_2,iVar17,auStack_9c + 1);
          if (iVar17 != 0) {
            iVar22 = -1;
          }
          uVar3 = uVar3 & *(uint *)(iVar18 + 8);
          iVar18 = FUN_800174e0();
        } while (iVar18 == 0);
        uVar3 = 0;
      }
      else {
        FUN_8001730c(DAT_8002abb4 + -0x6bc4);
        uVar3 = 0xffffffff;
      }
    }
  }
  return uVar3;
}


