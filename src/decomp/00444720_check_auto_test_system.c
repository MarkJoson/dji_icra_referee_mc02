extern void dbgv(const char*,unsigned);
/* 00444720 check_auto_test_system */

void check_auto_test_system(void)

{
  char cVar1;
  ushort uVar2;
  bool bVar3;
  bool bVar4;
  bool bVar5;
  size_t sVar6;
  int iVar7;
  int iVar8;
  byte *pbVar9;
  int iVar10;
  int iVar11;
  char *__s1;
  char *__s2;
  int iVar12;
  int_u *piVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  uint uVar16;
  char *pcVar17;
  int_u *piVar18;
  uint uVar19;
  uint uVar20;
  undefined4 uVar21;
  
  do {
    puVar15 = &DAT_01897914;
    piVar13 = &DAT_01897994;
    puVar14 = (undefined4 *)*puVar15;
    if (puVar14 != (undefined4 *)0x0) {
      *piVar13 = (int)puVar14;
      *(undefined2 *)(piVar13 + 1) = 0;
      *(undefined2 *)((int)piVar13 + 6) = 0;
      if (((char *)*puVar14 != (char *)0x0) && (sVar6 = strlen((char *)*puVar14), sVar6 < 0x100)) {
        iVar11 = puVar14[1];
        if (*(short_u *)(puVar14 + 5) == 0) {
          if ((iVar11 == 0) && (puVar14[3] == 0)) {
LAB_004447e8:
            iVar7 = puVar14[2];
            if (*(short_u *)((int)puVar14 + 0x16) == 0) {
              if ((iVar7 == 0) && (puVar14[4] == 0)) {
LAB_00444830:
                if (((iVar11 != 0) || (iVar7 != 0)) && (uVar16 = 0, *(byte *)(puVar14 + 6) < 0x33))
                {
                  while( true ) {
                    iVar11 = *piVar13;
                    uVar2 = *(ushort *)(iVar11 + 0x14);
                    if (uVar2 <= uVar16) break;
                    iVar7 = *(int_u *)(iVar11 + 4);
                    piVar18 = (int_u *)(iVar7 + uVar16 * 0x30);
                    pcVar17 = (char *)piVar18[1];
                    if (pcVar17 == (char *)0x0) goto LAB_00444b98;
                    sVar6 = strlen(pcVar17);
                    uVar20 = 0;
                    if (0xff < sVar6) goto LAB_00444b98;
                    iVar12 = iVar7;
                    for (; uVar20 != uVar16; uVar20 = uVar20 + 1 & 0xffff) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(iVar11 + 0xc) + (uVar20 >> 3)) >>
                            (uVar20 & 7) & 1U) != 0) &&
                         (iVar8 = strcmp(*(char **)(iVar12 + 4),pcVar17), iVar8 == 0))
                      goto LAB_00444b98;
                      iVar12 = iVar12 + 0x30;
                    }
                    uVar21 = 1;
                    if (((*piVar18 == 0) && (piVar18[2] != 0)) && (uVar21 = 0, piVar18[10] == 0))
                    goto LAB_00444b98;
                    iVar12 = FUN_00444550(piVar18,uVar21);
                    uVar20 = uVar16 + 1;
                    if (iVar12 == 0) goto LAB_00444b98;
                    bVar3 = *(char *)(piVar18 + 3) == -1;
                    bVar4 = *(char *)(piVar18 + 8) == -1;
                    while (uVar20 = uVar20 & 0xffff, uVar20 != uVar2) {
                      iVar12 = iVar7 + uVar20 * 0x30;
                      if (*(char **)(iVar12 + 4) == (char *)0x0) goto LAB_00444b98;
                      iVar8 = strcmp(pcVar17,*(char **)(iVar12 + 4));
                      if (iVar8 != 0) break;
                      iVar8 = FUN_00444550(iVar12,uVar21);
                      if (iVar8 == 0) goto LAB_00444b98;
                      if (*(char *)(iVar12 + 0xc) == -1) {
                        bVar5 = true;
                      }
                      else {
                        bVar5 = false;
                        if (bVar3) goto LAB_00444b98;
                      }
                      bVar3 = bVar5;
                      if (*(char *)(iVar12 + 0x20) == -1) {
                        bVar4 = true;
                        uVar20 = uVar20 + 1;
                      }
                      else {
                        if (bVar4) goto LAB_00444b98;
                        uVar20 = uVar20 + 1;
                        bVar4 = false;
                      }
                    }
                    *(short_u *)(piVar13 + 1) = *(short_u *)(piVar13 + 1) + 1;
                    pbVar9 = (byte *)(*(int_u *)(iVar11 + 0xc) + (uVar16 >> 3));
                    *pbVar9 = (byte)(1 << (uVar16 & 7)) | *pbVar9;
                    uVar16 = uVar20;
                  }
                  uVar16 = 0;
                  while( true ) {
                    iVar11 = *piVar13;
                    uVar2 = *(ushort *)(iVar11 + 0x16);
                    if (uVar2 <= uVar16) break;
                    iVar12 = *(int_u *)(iVar11 + 8);
                    iVar8 = iVar12 + uVar16 * 0x10;
                    iVar7 = FUN_00444648(iVar8);
                    if (iVar7 == 0) goto LAB_00444b98;
                    iVar7 = iVar12;
                    for (uVar20 = 0; uVar19 = uVar16, uVar20 != uVar16; uVar20 = uVar20 + 1 & 0xffff
                        ) {
                      if ((((int)(uint)*(byte *)(*(int_u *)(iVar11 + 0x10) + (uVar20 >> 3)) >>
                            (uVar20 & 7) & 1U) != 0) &&
                         (iVar10 = strcmp(*(char **)(iVar7 + 4),*(char **)(iVar8 + 4)), iVar10 == 0)
                         ) goto LAB_00444b98;
                      iVar7 = iVar7 + 0x10;
                    }
                    while( true ) {
                      uVar19 = uVar19 + 1 & 0xffff;
                      if (uVar19 == uVar2) break;
                      iVar7 = iVar12 + uVar19 * 0x10;
                      pcVar17 = *(char **)(iVar7 + 4);
                      if (pcVar17 == (char *)0x0) goto LAB_00444b98;
                      iVar10 = strcmp(*(char **)(iVar8 + 4),pcVar17);
                      if (iVar10 != 0) break;
                      iVar7 = FUN_00444648(iVar7);
                      if (iVar7 == 0) goto LAB_00444b98;
                    }
                    *(short_u *)((int)piVar13 + 6) = *(short_u *)((int)piVar13 + 6) + 1;
                    pbVar9 = (byte *)(*(int_u *)(iVar11 + 0x10) + (uVar16 >> 3));
                    *pbVar9 = (byte)(1 << (uVar16 & 7)) | *pbVar9;
                    uVar16 = uVar19;
                  }
                  *(undefined1 *)(piVar13 + 2) = 1;
                  *(undefined1 *)((int)piVar13 + 9) = *(undefined1 *)(puVar14 + 6);
                  DAT_01897992 = DAT_01897992 + 1;
                  goto LAB_00444bb0;
                }
              }
            }
            else if ((iVar7 != 0) && (puVar14[4] != 0)) goto LAB_00444830;
          }
        }
        else if ((iVar11 != 0) && (puVar14[3] != 0)) goto LAB_004447e8;
      }
LAB_00444b98:
      DAT_01897990 = DAT_01897990 + 1;
      *(undefined1 *)(piVar13 + 2) = 2;
    }
LAB_00444bb0:
    puVar15 = puVar15 + 1;
    piVar13 = piVar13 + 4;
    if (puVar15 == &DAT_0189798c) {
      pcVar17 = &DAT_0189799c;
      uVar16 = 1;
      do {
        if (*pcVar17 != '\0') {
          for (uVar20 = uVar16; uVar20 != 0x1e; uVar20 = uVar20 + 1 & 0xffff) {
            iVar11 = uVar20 * 0x10;
            if (((((&DAT_0189799c)[iVar11] != '\0') &&
                 ((cVar1 = *pcVar17, cVar1 == '\x01' || ((&DAT_0189799c)[iVar11] == '\x01')))) &&
                (*(undefined4 **)(pcVar17 + -8) != (undefined4 *)0x0)) &&
               ((((undefined4 *)(&DAT_01897994)[uVar20 * 4] != (undefined4 *)0x0 &&
                 (__s1 = (char *)**(undefined4 **)(pcVar17 + -8), __s1 != (char *)0x0)) &&
                ((__s2 = *(char **)(&DAT_01897994)[uVar20 * 4], __s2 != (char *)0x0 &&
                 (iVar7 = strcmp(__s1,__s2), iVar7 == 0)))))) {
              if (cVar1 == '\x01') {
                *pcVar17 = '\x02';
                DAT_01897992 = DAT_01897992 + -1;
                DAT_01897990 = DAT_01897990 + 1;
              }
              if ((&DAT_0189799c)[iVar11] == '\x01') {
                (&DAT_0189799c)[iVar11] = 2;
                DAT_01897992 = DAT_01897992 + -1;
                DAT_01897990 = DAT_01897990 + 1;
              }
            }
          }
        }
        uVar16 = uVar16 + 1 & 0xffff;
        pcVar17 = pcVar17 + 0x10;
      } while (uVar16 != 0x1f);
      return;
    }
  } while( true );
}


