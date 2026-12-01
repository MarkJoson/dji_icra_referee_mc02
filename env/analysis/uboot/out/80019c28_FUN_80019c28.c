/* 80019c28 FUN_80019c28 */

uint FUN_80019c28(int *param_1)

{
  bool bVar1;
  bool bVar2;
  char *pcVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  uint uVar8;
  byte bVar9;
  int *piVar10;
  uint uVar11;
  undefined1 *puVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  int iVar17;
  int *piVar18;
  char *pcVar19;
  int *piVar20;
  undefined4 local_50;
  int *local_4c;
  uint local_44;
  uint local_40;
  int *local_3c;
  
  piVar18 = param_1;
  do {
    while( true ) {
      do {
        if (piVar18 == (int *)0x0) {
          local_4c = (int *)0x0;
          local_40 = 0;
          local_44 = 0;
          bVar2 = false;
          bVar1 = true;
          uVar15 = 0;
          uVar13 = 0;
          local_3c = (int *)0x0;
          piVar18 = (int *)0x0;
          local_50 = 0;
          uVar8 = 0xb;
          goto LAB_80019d24;
        }
        iVar5 = piVar18[4];
        piVar18 = (int *)piVar18[2];
      } while ((iVar5 != 0xc) && (iVar5 != 6));
      if (piVar18 == (int *)0x0) goto LAB_80019c9c;
      if (iVar5 != 0xc) break;
      if ((piVar18[4] == 0xc) && (*(int *)piVar18[1] != 0)) goto LAB_80019c9c;
    }
  } while ((iVar5 != 6) || (piVar18[4] == 0xc));
LAB_80019c9c:
  FUN_80018730();
  *(undefined4 *)(DAT_8002abb4 + -0x4908) = 0;
  return 1;
LAB_80019d24:
  if (param_1 == (int *)0x0) {
    return uVar15;
  }
  if (param_1[4] - 6U < 3) {
    FUN_8001743c();
    iVar5 = FUN_800174e0();
    if (iVar5 != 0) {
      return 1;
    }
    if (local_4c == (int *)0x0) {
      uVar13 = 0;
      local_4c = param_1;
    }
    bVar2 = false;
    uVar11 = param_1[4];
  }
  else {
    uVar11 = param_1[4];
  }
  if ((uVar11 != uVar8) || (!bVar1)) {
    if (uVar11 == 2) {
      if (local_40 == 0) {
        local_44 = 0;
LAB_8001a094:
        if (uVar11 == 9) {
          if (uVar13 == 0) goto LAB_8001a5f4;
          iVar5 = *param_1;
        }
        else if (uVar11 == 10) {
          if (uVar13 == 0) {
            local_4c = (int *)0x0;
          }
          else {
            bVar2 = true;
          }
LAB_8001a0d4:
          iVar5 = *param_1;
        }
        else {
          iVar5 = *param_1;
        }
LAB_8001a0d8:
        if (iVar5 != 0) {
          iVar14 = *(int *)(DAT_8002abb4 + -0x490c);
          uVar15 = 0xffffffff;
          if (iVar5 == 1) {
            piVar20 = (int *)param_1[1];
            if (piVar20[2] == 0) {
              iVar17 = *piVar20;
              iVar5 = 0;
              if (iVar17 != 0) {
                while( true ) {
                  iVar16 = *(int *)(iVar17 + iVar5 * 4);
                  iVar6 = FUN_80018cc0(iVar16);
                  if (iVar6 == 0) break;
                  iVar5 = iVar5 + 1;
                }
                if ((iVar5 == 0) || (iVar16 != 0)) {
                  iVar5 = 0;
                  while( true ) {
                    iVar16 = iVar5 * 4;
                    piVar10 = (int *)(*piVar20 + iVar16);
                    iVar6 = *piVar10;
                    iVar17 = FUN_80018cc0(iVar6);
                    if (iVar17 == 0) break;
                    iVar17 = FUN_800189d0(iVar6);
                    FUN_80018fec(iVar17);
                    if (iVar17 != *(int *)(*piVar20 + iVar16)) {
                      piVar20[3] = piVar20[3] + -1;
                      FUN_8001ccc4(iVar17);
                    }
                    iVar5 = iVar5 + 1;
                  }
                  if (piVar20[3] != 0) {
                    iVar5 = 2;
                    iVar14 = 0;
                    puVar12 = (undefined1 *)0x0;
                    for (; *piVar10 != 0; piVar10 = piVar10 + 1) {
                      iVar17 = FUN_800189d0();
                      iVar6 = FUN_80022544(iVar17);
                      puVar12 = (undefined1 *)FUN_800188b4(puVar12,iVar6 + iVar5);
                      if (iVar14 == 0) {
                        *puVar12 = 0;
                      }
                      else {
                        FUN_80022490(puVar12,DAT_8002abb4 + -0x6848);
                      }
                      FUN_80022490(puVar12,iVar17);
                      iVar5 = FUN_80022544(puVar12);
                      iVar5 = iVar5 + 3;
                      if (iVar17 != *piVar10) {
                        FUN_8001ccc4(iVar17);
                      }
                      iVar14 = iVar14 + 1;
                    }
                    iVar5 = FUN_80022544(puVar12);
                    puVar12[iVar5] = 10;
                    (puVar12 + iVar5)[1] = 0;
                    FUN_80019a7c(puVar12,5);
                    FUN_8001ccc4(puVar12);
                    uVar15 = *DAT_8002ada0;
                    goto LAB_8001a53c;
                  }
                  iVar6 = FUN_80022514(iVar6,0x3b);
                  iVar17 = *piVar20;
                  if (iVar6 == 0) {
                    iVar17 = FUN_80016ab4(*(undefined4 *)(iVar17 + iVar16));
                    if (iVar17 == 0) {
                      iVar17 = *piVar20;
                      iVar5 = DAT_8002abb4 + -0x6d94;
                      goto LAB_8001a494;
                    }
                    bVar9 = iVar14 != 0;
                    if (*(undefined **)(iVar17 + 0xc) == PTR_FUN_8002adc4) {
                      bVar9 = bVar9 | 2;
                    }
                    if (piVar20[1] - iVar5 <= *(int *)(iVar17 + 4)) {
                      iVar14 = *piVar20;
                      *piVar20 = iVar14 + iVar16;
                      uVar15 = (**(code **)(iVar17 + 0xc))
                                         (iVar17,bVar9,piVar20[1] - iVar5,iVar14 + iVar16 + iVar16);
                      if (*(int *)(iVar17 + 8) == 0) {
                        *(undefined4 *)(DAT_8002abb4 + -0x4908) = 0;
                        iVar14 = *piVar20;
                      }
                      else {
                        iVar14 = *piVar20;
                      }
                      *piVar20 = iVar14 + iVar5 * -4;
                      goto LAB_8001a53c;
                    }
                    FUN_80016a80(iVar17,bVar9);
                  }
                  else {
                    iVar5 = DAT_8002abb4 + -0x6dcc;
LAB_8001a494:
                    FUN_8001730c(iVar5,*(undefined4 *)(iVar17 + iVar16));
                  }
                  uVar15 = 0xffffffff;
                }
                else {
                  for (iVar5 = 0; *(int *)(*piVar20 + iVar5) != 0; iVar5 = iVar5 + 4) {
                    uVar7 = FUN_8002258c();
                    puVar12 = (undefined1 *)FUN_80022514(uVar7,0x3d);
                    if (puVar12 != (undefined1 *)0x0) {
                      *puVar12 = 0;
                    }
                    FUN_8001ccc4(uVar7);
                    iVar14 = FUN_800189d0(*(undefined4 *)(*piVar20 + iVar5));
                    FUN_80018fec(iVar14);
                    if (iVar14 != *(int *)(*piVar20 + iVar5)) {
                      FUN_8001ccc4(iVar14);
                    }
                  }
                  uVar15 = 0;
                }
              }
            }
            else {
              uVar15 = FUN_80019c28();
LAB_8001a53c:
              if ((int)uVar15 < -1) {
                *DAT_8002ada0 = -uVar15 - 2;
                return 0xfffffffe;
              }
            }
          }
          uVar8 = (uint)(uVar15 != 0);
          *DAT_8002ada0 = uVar8;
          if ((uVar11 & 0xfffffffd) == 1) {
            local_40 = uVar15;
          }
          else if (uVar11 == 7) {
            uVar13 = uVar8 ^ 1;
          }
          else if (uVar11 == 8) {
            uVar13 = uVar8;
          }
          if (uVar15 == 0) {
            uVar8 = param_1[3] ^ 3;
          }
          else {
            if (uVar8 == 0) {
              uVar11 = 0xb;
              bVar1 = true;
              uVar15 = 0;
              goto LAB_8001a5f8;
            }
            uVar8 = param_1[3] ^ 2;
          }
          bVar1 = true;
          if (uVar8 != 0) {
            uVar11 = 0xb;
          }
          goto LAB_8001a5f8;
        }
      }
      else {
        local_44 = local_40;
      }
    }
    else if (uVar11 == 4) {
      if (local_40 != 0) {
        local_44 = local_40;
        goto LAB_8001a094;
      }
      local_44 = 0;
    }
    else {
      if (uVar11 == 3) {
        if (local_44 == 0) {
          return uVar15;
        }
        iVar5 = *param_1;
        goto LAB_8001a0d8;
      }
      if (uVar11 == 6) {
        if (*param_1 != 0) {
          if (piVar18 == (int *)0x0) {
            piVar20 = (int *)**(undefined4 **)(param_1[2] + 4);
            if (piVar20 == (int *)0x0) goto LAB_8001a5f4;
            uVar7 = **(undefined4 **)param_1[1];
            iVar5 = FUN_80022544(uVar7);
            piVar18 = (int *)FUN_800186d8(4);
            iVar14 = 0;
            for (; *piVar20 != 0; piVar20 = piVar20 + 1) {
              pcVar3 = (char *)FUN_800189d0();
              pcVar19 = pcVar3;
              while (*pcVar19 != '\0') {
                if (*pcVar19 == ' ') {
                  pcVar19 = pcVar19 + 1;
                }
                else {
                  pcVar4 = (char *)FUN_80022514(pcVar19,0x20);
                  if (pcVar4 == (char *)0x0) {
                    iVar17 = FUN_80022544(pcVar19);
                    pcVar4 = pcVar19 + iVar17;
                  }
                  else {
                    iVar17 = (int)pcVar4 - (int)pcVar19;
                  }
                  piVar18 = (int *)FUN_800188b4(piVar18,(iVar14 + 2) * 4);
                  piVar10 = piVar18 + iVar14;
                  iVar6 = FUN_800186d8(iVar5 + 2 + iVar17);
                  *piVar10 = iVar6;
                  FUN_80018630(iVar6,uVar7);
                  FUN_80022490(*piVar10,DAT_8002abbc + 0x6c30);
                  FUN_800224c8(*piVar10,pcVar19,iVar17);
                  iVar14 = iVar14 + 1;
                  *(undefined1 *)(*piVar10 + iVar5 + iVar17 + 1) = 0;
                  pcVar19 = pcVar4;
                }
              }
              if (pcVar3 != (char *)*piVar20) {
                FUN_8001ccc4(pcVar3);
              }
            }
            piVar18[iVar14] = 0;
            local_50 = **(undefined4 **)param_1[1];
            **(undefined4 **)param_1[1] = 0;
            uVar13 = 1;
            iVar5 = *piVar18;
            local_3c = piVar18;
          }
          else {
            iVar5 = *piVar18;
          }
          if (iVar5 != 0) {
            if (**(int **)param_1[1] != 0) {
              FUN_8001ccc4();
            }
            **(int **)param_1[1] = *piVar18;
            piVar18 = piVar18 + 1;
            goto LAB_8001a0d4;
          }
          FUN_8001ccc4();
          FUN_8001ccc4(local_3c);
          **(undefined4 **)param_1[1] = local_50;
          uVar11 = 0xb;
          bVar1 = true;
          uVar13 = 0;
          piVar18 = (int *)0x0;
          goto LAB_8001a5f8;
        }
      }
      else if (uVar11 != 0xc) goto LAB_8001a094;
    }
LAB_8001a5f4:
    uVar11 = 0xb;
    bVar1 = true;
  }
  else {
    bVar1 = param_1[3] != 1;
  }
LAB_8001a5f8:
  if (bVar2) {
    param_1 = local_4c;
  }
  else {
    param_1 = (int *)param_1[2];
  }
  uVar8 = uVar11;
  goto LAB_80019d24;
}


