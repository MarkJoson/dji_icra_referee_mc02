/* 800145d4 FUN_800145d4 */

undefined4 FUN_800145d4(undefined4 param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  bool bVar1;
  uint *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  byte bVar9;
  byte bVar10;
  byte bVar11;
  uint uVar6;
  byte *pbVar7;
  char cVar12;
  int iVar8;
  int *piVar13;
  uint uVar14;
  undefined4 uVar15;
  int iVar16;
  uint uVar17;
  int iVar18;
  uint uVar19;
  code *pcVar20;
  int in_k0;
  uint uVar21;
  undefined1 auStack_48 [32];
  
  iVar16 = *(int *)(in_k0 + 8);
  iVar3 = FUN_800134dc(DAT_8002abbc + 0x79ec);
  if (iVar3 == 0) {
    iVar3 = 0;
  }
  else {
    iVar3 = FUN_80022c74(iVar3,0,0x10);
  }
  if (1 < param_3) {
    iVar3 = FUN_80022c74(param_4[1],0,0x10);
  }
  if (iVar3 == 0) {
    iVar3 = DAT_8002abbc + 0x7eb4;
  }
  else {
    iVar4 = FUN_80017d74(iVar3);
    if (iVar4 == 0) {
      if (param_3 == 3) {
        iVar4 = FUN_80022c74(param_4[2],0,10);
        if (iVar4 == 0) {
LAB_80014d2c:
          iVar4 = iVar16;
        }
        else if (iVar4 != iVar16) {
          piVar13 = (int *)(DAT_8002abbc + 0x4330);
          do {
            if (piVar13 == (int *)(DAT_8002abbc + 0x4360)) {
              FUN_8001730c(DAT_8002abbc + 0x7ff0,iVar4,iVar16);
              goto LAB_80014d2c;
            }
            iVar5 = *piVar13;
            piVar13 = piVar13 + 1;
          } while (iVar4 != iVar5);
          FUN_80013e7c(iVar4,0);
        }
      }
      else {
        iVar4 = iVar16;
      }
      iVar5 = FUN_80013f80(*param_4);
      if (iVar5 == 0) {
        iVar5 = DAT_8002abbc + 0x7ea4;
      }
      else {
        iVar5 = DAT_8002abbc + 0x7eac;
      }
      FUN_8001729c(DAT_8002abbc + 0x7f08,iVar5,iVar3,iVar4);
      iVar5 = FUN_80013f80(*param_4);
      if (iVar5 == 0) {
        iVar5 = FUN_80013ce0(iVar3);
LAB_80014b8c:
        if (iVar5 < 1) {
          FUN_80017250(DAT_8002abb4 + -0x7a50);
          FUN_8001730c(DAT_8002abbc + 0x7fd0);
          uVar15 = 1;
        }
        else {
          iVar18 = FUN_80013f80(*param_4);
          if (iVar18 == 0) {
            iVar18 = DAT_8002abbc + 0x7ea4;
          }
          else {
            iVar18 = DAT_8002abbc + 0x7eac;
          }
          FUN_8001729c(DAT_8002abbc + 0x7f40,iVar18);
          FUN_8001729c(DAT_8002abbc + 0x7f58,iVar5,iVar5);
          FUN_8001729c(DAT_8002abbc + 0x7f84,iVar3);
          FUN_80021f08(iVar3,iVar5);
          FUN_800232a8(auStack_48,DAT_8002abbc + 0x7fa8,iVar5);
          FUN_80013484(DAT_8002abbc + 0x7fb0,auStack_48);
          FUN_800232a8(auStack_48,DAT_8002abbc + 0x7fbc,iVar3);
          FUN_80013484(DAT_8002abbc + 0x7fc4,auStack_48);
          uVar15 = 0;
        }
        if (iVar4 == iVar16) {
          return uVar15;
        }
        FUN_80013e7c(iVar16,1);
        return uVar15;
      }
      *(int *)(DAT_8002abb4 + -0x4da8) = iVar3;
      *DAT_8002acc8 = PTR_LAB_8002abac + 0x3cb0;
      *DAT_8002accc = PTR_LAB_8002abac + 0x3f38;
      *DAT_8002acc0 = 0xd;
      *DAT_8002acb0 = 0;
      *DAT_8002acb4 = 0;
      *DAT_8002acd4 = 0x23;
      FUN_800141fc();
      FUN_80014220();
      uVar14 = 0;
      uVar21 = 0xffffffff;
LAB_80014844:
      do {
        *DAT_8002acd8 = DAT_8002acdc;
        while (iVar5 = FUN_800171a4(), iVar5 != 1) {
          if (iVar5 == 3) {
            iVar5 = 0;
LAB_80014b40:
            iVar18 = 100;
            do {
              iVar8 = FUN_800171d4();
              if (iVar8 != 0) {
                FUN_800171a4(1000);
              }
              FUN_8001e5dc(1000);
              iVar18 = iVar18 + -1;
            } while (iVar18 != 0);
            goto LAB_80014b8c;
          }
        }
        bVar9 = FUN_800171a4();
        if (((int)(char)bVar9 & 0xe0U) != 0) {
          bVar10 = FUN_800171a4();
          if (((int)(char)bVar10 & 0xe0U) != 0) {
            uVar14 = (int)(char)bVar10 - 0x20U & 0xff;
            pcVar20 = (code *)PTR_FUN_8002ace8;
            if (uVar14 != uVar21) {
              pcVar20 = (code *)PTR_FUN_8002ace4;
            }
            (*pcVar20)();
            bVar11 = FUN_800171a4();
            uVar17 = (uint)(char)bVar11;
            uVar21 = uVar14;
            if ((uVar17 & 0xe0) != 0) {
              uVar19 = (uint)bVar9 + (uint)bVar10 + (uint)bVar11;
              uVar6 = (int)(char)bVar9 - 0x20U & 0xff;
              iVar5 = uVar6 - 2;
              if (uVar6 != 0) {
LAB_800149c8:
                do {
                  bVar1 = iVar5 < 2;
                  while( true ) {
                    do {
                      while( true ) {
                        if (bVar1) {
                          cVar12 = FUN_800171a4();
                          if (((((int)cVar12 & 0xe0U) == 0) ||
                              ((int)cVar12 != (((uVar19 & 0xff) >> 6) + uVar19 & 0x3f) + 0x20)) ||
                             (cVar12 = FUN_800171a4(), cVar12 != '\r')) goto LAB_80014abc;
                          if (uVar17 == 0x53) {
                            FUN_8001436c();
                            goto LAB_80014d38;
                          }
                          FUN_800140dc(uVar14);
                          if (uVar17 != 0x42) goto LAB_80014844;
                          iVar5 = *(int *)(DAT_8002abb4 + -0x4da0) -
                                  *(int *)(DAT_8002abb4 + -0x4da8);
                          goto LAB_80014b40;
                        }
                        bVar9 = FUN_800171a4();
                        puVar2 = DAT_8002acd8;
                        if (((int)(char)bVar9 & 0xe0U) == 0) goto LAB_80014abc;
                        uVar19 = uVar19 + bVar9;
                        iVar5 = iVar5 + -1;
                        if (uVar17 != 0x44) break;
                        FUN_800142c0();
                        bVar1 = iVar5 < 2;
                      }
                      bVar1 = iVar5 < 2;
                    } while (uVar17 != 0x53);
                    pbVar7 = (byte *)*DAT_8002acd8;
                    *DAT_8002acd8 = (uint)(pbVar7 + 1);
                    *pbVar7 = bVar9;
                    uVar6 = *puVar2;
                    if (DAT_8002acdc + 0x14 <= uVar6) break;
                    bVar1 = iVar5 < 2;
                  }
                  *puVar2 = uVar6 - 1;
                } while( true );
              }
              bVar9 = FUN_800171a4();
              if (((int)(char)bVar9 & 0xe0U) != 0) {
                bVar10 = FUN_800171a4();
                if (((int)(char)bVar10 & 0xe0U) != 0) {
                  uVar19 = uVar19 + bVar9 + (uint)bVar10;
                  iVar5 = ((int)(char)bVar9 - 0x20U & 0xff) * 0x5f +
                          ((int)(char)bVar10 - 0x20U & 0xff);
                  bVar9 = FUN_800171a4();
                  if ((((int)(char)bVar9 & 0xe0U) != 0) &&
                     ((int)(char)bVar9 == (((uVar19 & 0xff) >> 6) + uVar19 & 0x3f) + 0x20)) {
                    uVar19 = uVar19 + bVar9;
                    goto LAB_800149c8;
                  }
                }
              }
            }
          }
        }
LAB_80014abc:
        FUN_80014270();
        FUN_8001416c(uVar14);
LAB_80014d38:
      } while( true );
    }
    iVar3 = DAT_8002abbc + 0x7ed8;
  }
  FUN_8001730c(iVar3);
  return 1;
}


