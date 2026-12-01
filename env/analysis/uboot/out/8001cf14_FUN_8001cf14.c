/* 8001cf14 FUN_8001cf14 */

int * FUN_8001cf14(int param_1)

{
  uint uVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  int *piVar10;
  int *piVar11;
  int *piVar12;
  uint uVar13;
  int iVar14;
  uint uVar15;
  int iVar16;
  
  iVar7 = DAT_8002abb4;
  uVar6 = param_1 + 0xb;
  if (param_1 < 0) {
    return (int *)0x0;
  }
  iVar14 = DAT_8002abb4 + -0x5ca0;
  if ((int)uVar6 < 0x17) {
    uVar15 = 0x10;
    uVar6 = 2;
LAB_8001cf8c:
    piVar2 = (int *)((int *)(iVar14 + uVar15))[3];
    if (piVar2 == (int *)(iVar14 + uVar15)) {
      piVar11 = piVar2 + 2;
      piVar2 = (int *)piVar2[5];
      uVar5 = uVar6 + 2;
      if (piVar2 == piVar11) goto LAB_8001d0a0;
      uVar6 = piVar2[1];
    }
    else {
      uVar6 = piVar2[1];
    }
    iVar7 = piVar2[3];
    iVar14 = piVar2[2];
    *(int *)(iVar14 + 0xc) = iVar7;
    *(int *)(iVar7 + 8) = iVar14;
    iVar7 = (int)piVar2 + (uVar6 & 0xfffffffc);
LAB_8001d068:
    *(uint *)(iVar7 + 4) = *(uint *)(iVar7 + 4) | 1;
    goto LAB_8001d588;
  }
  uVar15 = uVar6 & 0xfffffff8;
  uVar1 = uVar6 >> 9;
  if (uVar15 < 0x1f8) {
    uVar6 = uVar6 >> 3;
    goto LAB_8001cf8c;
  }
  uVar5 = 0x3f;
  if (uVar1 != 0) {
    if (uVar1 < 5) {
      uVar5 = (uVar6 >> 6) + 0x38;
    }
    else if (uVar1 < 0x15) {
      uVar5 = uVar1 + 0x5b;
    }
    else if (uVar1 < 0x55) {
      uVar5 = (uVar6 >> 0xc) + 0x6e;
    }
    else if (uVar1 < 0x155) {
      uVar5 = (uVar6 >> 0xf) + 0x77;
    }
    else {
      uVar5 = 0x7e;
      if (uVar1 < 0x555) {
        uVar5 = (uVar6 >> 0x12) + 0x7c;
      }
    }
  }
  piVar11 = (int *)(iVar14 + uVar5 * 8);
  for (piVar2 = (int *)piVar11[3]; piVar2 != piVar11; piVar2 = (int *)piVar2[3]) {
    uVar6 = piVar2[1];
    iVar16 = (uVar6 & 0xfffffffc) - uVar15;
    if (0xf < iVar16) goto LAB_8001d0a0;
    if (-1 < iVar16) {
      iVar7 = piVar2[3];
      iVar14 = piVar2[2];
      *(int *)(iVar14 + 0xc) = iVar7;
      *(int *)(iVar7 + 8) = iVar14;
      iVar7 = (int)piVar2 + (uVar6 & 0xfffffffc);
      goto LAB_8001d068;
    }
  }
  uVar5 = uVar5 + 1;
LAB_8001d0a0:
  piVar2 = *(int **)(DAT_8002abb4 + -0x5c90);
  piVar11 = (int *)(DAT_8002abb4 + -0x5c98);
  if (piVar2 != piVar11) {
    uVar6 = piVar2[1];
    uVar1 = uVar6 & 0xfffffffc;
    uVar9 = uVar1 - uVar15;
    if (0xf < (int)uVar9) {
      iVar14 = (int)piVar2 + uVar15;
      piVar2[1] = uVar15 | 1;
      *(int *)(iVar7 + -0x5c8c) = iVar14;
      *(int *)(iVar7 + -0x5c90) = iVar14;
      *(int **)(iVar14 + 0xc) = piVar11;
      *(int **)(iVar14 + 8) = piVar11;
      *(uint *)(iVar14 + 4) = uVar9 | 1;
      *(uint *)(iVar14 + uVar9) = uVar9;
      goto LAB_8001d588;
    }
    *(int **)(DAT_8002abb4 + -0x5c8c) = piVar11;
    *(int **)(iVar7 + -0x5c90) = piVar11;
    if (-1 < (int)uVar9) {
      *(uint *)((int)piVar2 + uVar1 + 4) = *(uint *)((int)piVar2 + uVar1 + 4) | 1;
      goto LAB_8001d588;
    }
    uVar9 = uVar6 >> 9;
    if (uVar1 < 0x200) {
      *(uint *)(iVar7 + -0x5c9c) =
           1 << ((int)(uVar6 >> 3) >> 2 & 0x1fU) | *(uint *)(iVar7 + -0x5c9c);
      iVar8 = iVar14 + (uVar6 >> 3) * 8;
      iVar4 = *(int *)(iVar8 + 8);
    }
    else {
      if (uVar9 < 5) {
        iVar16 = (uVar6 >> 6) + 0x38;
      }
      else if (uVar9 < 0x15) {
        iVar16 = uVar9 + 0x5b;
      }
      else if (uVar9 < 0x55) {
        iVar16 = (uVar6 >> 0xc) + 0x6e;
      }
      else if (uVar9 < 0x155) {
        iVar16 = (uVar6 >> 0xf) + 0x77;
      }
      else {
        iVar16 = 0x7e;
        if (uVar9 < 0x555) {
          iVar16 = (uVar6 >> 0x12) + 0x7c;
        }
      }
      iVar3 = iVar14 + iVar16 * 8;
      iVar8 = *(int *)(iVar3 + 8);
      iVar4 = iVar8;
      if (iVar8 == iVar3) {
        *(uint *)(iVar7 + -0x5c9c) = 1 << (iVar16 >> 2 & 0x1fU) | *(uint *)(iVar7 + -0x5c9c);
      }
      else {
        do {
          if ((*(uint *)(iVar4 + 4) & 0xfffffffc) <= uVar1) {
            iVar8 = *(int *)(iVar4 + 0xc);
            goto LAB_8001d208;
          }
          iVar4 = *(int *)(iVar4 + 8);
        } while (iVar4 != iVar3);
        iVar8 = *(int *)(iVar4 + 0xc);
      }
    }
LAB_8001d208:
    piVar2[3] = iVar8;
    piVar2[2] = iVar4;
    *(int **)(iVar8 + 8) = piVar2;
    *(int **)(iVar4 + 0xc) = piVar2;
  }
  uVar1 = 1 << ((int)uVar5 >> 2 & 0x1fU);
  uVar6 = *(uint *)(iVar7 + -0x5c9c);
  if (uVar1 <= uVar6) {
    if ((uVar1 & uVar6) == 0) {
      uVar5 = uVar5 & 0xfffffffc;
      do {
        uVar1 = uVar1 << 1;
        uVar5 = uVar5 + 4;
      } while ((uVar1 & uVar6) == 0);
    }
    do {
      piVar10 = (int *)(iVar14 + uVar5 * 8);
      uVar6 = uVar5;
      piVar12 = piVar10;
      do {
        for (piVar2 = (int *)piVar12[3]; piVar2 != piVar12; piVar2 = (int *)piVar2[3]) {
          uVar13 = piVar2[1] & 0xfffffffc;
          uVar9 = uVar13 - uVar15;
          if (0xf < (int)uVar9) {
            iVar14 = (int)piVar2 + uVar15;
            piVar2[1] = uVar15 | 1;
            iVar16 = piVar2[3];
            iVar4 = piVar2[2];
            *(int *)(iVar4 + 0xc) = iVar16;
            *(int *)(iVar16 + 8) = iVar4;
            *(int *)(iVar7 + -0x5c8c) = iVar14;
            *(int *)(iVar7 + -0x5c90) = iVar14;
            *(int **)(iVar14 + 0xc) = piVar11;
            *(int **)(iVar14 + 8) = piVar11;
            *(uint *)(iVar14 + 4) = uVar9 | 1;
            *(uint *)(iVar14 + uVar9) = uVar9;
            goto LAB_8001d588;
          }
          if (-1 < (int)uVar9) {
            *(uint *)((int)piVar2 + uVar13 + 4) = *(uint *)((int)piVar2 + uVar13 + 4) | 1;
            iVar7 = piVar2[3];
            iVar14 = piVar2[2];
            *(int *)(iVar14 + 0xc) = iVar7;
            *(int *)(iVar7 + 8) = iVar14;
            goto LAB_8001d588;
          }
        }
        uVar6 = uVar6 + 1;
        piVar12 = piVar12 + 2;
      } while ((uVar6 & 3) != 0);
      do {
        piVar2 = piVar10 + -2;
        if ((uVar5 & 3) == 0) {
          *(uint *)(iVar7 + -0x5c9c) = ~uVar1 & *(uint *)(iVar7 + -0x5c9c);
          break;
        }
        piVar10 = (int *)*piVar10;
        uVar5 = uVar5 - 1;
      } while (piVar10 == piVar2);
      uVar1 = uVar1 << 1;
      if (*(uint *)(iVar7 + -0x5c9c) < uVar1) {
        iVar16 = *(int *)(iVar7 + -0x5c98);
        goto LAB_8001d378;
      }
      if (uVar1 == 0) goto LAB_8001d374;
      for (; uVar5 = uVar6, (uVar1 & *(uint *)(iVar7 + -0x5c9c)) == 0; uVar1 = uVar1 << 1) {
        uVar6 = uVar6 + 4;
      }
    } while( true );
  }
  iVar16 = *(int *)(iVar7 + -0x5c98);
LAB_8001d378:
  iVar4 = DAT_8002abb4;
  uVar1 = *(uint *)(iVar16 + 4) & 0xfffffffc;
  uVar6 = uVar1 - uVar15;
  if ((int)uVar6 < 0x10) {
    uVar6 = iVar16 + uVar1;
    iVar8 = uVar15 + *(int *)(DAT_8002abb4 + -0x438c);
    if (*(int *)(DAT_8002abb4 + -0x5ef0) == -1) {
      uVar5 = iVar8 + 0x10;
    }
    else {
      uVar5 = iVar8 + 0x100fU & 0xfffff000;
    }
    uVar9 = FUN_8001e080(uVar5);
    iVar8 = DAT_8002abb4;
    if (uVar9 == 0xffffffff) goto LAB_8001d548;
    if ((uVar9 < uVar6) && (iVar16 != iVar14)) {
      iVar14 = *(int *)(iVar7 + -0x5c98);
    }
    else {
      iVar3 = uVar5 + *(int *)(DAT_8002abb4 + -0x43c0);
      *(int *)(DAT_8002abb4 + -0x43c0) = iVar3;
      if (uVar9 == uVar6) {
        *(uint *)(*(int *)(iVar7 + -0x5c98) + 4) = uVar5 + uVar1 | 1;
LAB_8001d51c:
        uVar6 = *(uint *)(iVar8 + -0x43c0);
        if (*(uint *)(DAT_8002abb4 + -0x4394) < uVar6) {
          *(uint *)(DAT_8002abb4 + -0x4394) = uVar6;
        }
        if (*(uint *)(DAT_8002abb4 + -0x4398) < uVar6) {
          *(uint *)(DAT_8002abb4 + -0x4398) = uVar6;
        }
      }
      else {
        if (*(int *)(iVar4 + -0x5ef0) == -1) {
          *(uint *)(DAT_8002abb4 + -0x5ef0) = uVar9;
        }
        else {
          *(uint *)(iVar8 + -0x43c0) = iVar3 + (uVar9 - uVar6);
        }
        iVar4 = 0;
        if ((uVar9 & 7) != 0) {
          iVar4 = 8 - (uVar9 & 7);
          uVar9 = uVar9 + iVar4;
        }
        iVar3 = (iVar4 - (uVar9 + uVar5)) + (uVar9 + uVar5 + 0xfff & 0xfffff000);
        iVar4 = FUN_8001e080(iVar3);
        if (iVar4 != -1) {
          *(int *)(iVar8 + -0x43c0) = iVar3 + *(int *)(iVar8 + -0x43c0);
          *(uint *)(iVar7 + -0x5c98) = uVar9;
          *(uint *)(uVar9 + 4) = iVar3 + (iVar4 - uVar9) | 1;
          if (iVar16 != iVar14) {
            if (uVar1 < 0x10) {
              *(undefined4 *)(*(int *)(iVar7 + -0x5c98) + 4) = 1;
              goto LAB_8001d548;
            }
            uVar6 = uVar1 - 0xc & 0xfffffff8;
            *(uint *)(iVar16 + 4) = uVar6 | *(uint *)(iVar16 + 4) & 1;
            *(undefined4 *)(iVar16 + uVar6 + 4) = 5;
            *(undefined4 *)(iVar16 + uVar6 + 8) = 5;
            if (0xf < uVar6) {
              FUN_8001ccc4(iVar16 + 8);
            }
          }
          goto LAB_8001d51c;
        }
      }
LAB_8001d548:
      iVar14 = *(int *)(iVar7 + -0x5c98);
    }
    uVar6 = (*(uint *)(iVar14 + 4) & 0xfffffffc) - uVar15;
    if ((int)uVar6 < 0x10) {
      return (int *)0x0;
    }
    piVar2 = *(int **)(iVar7 + -0x5c98);
  }
  else {
    piVar2 = *(int **)(iVar7 + -0x5c98);
  }
  piVar2[1] = uVar15 | 1;
  *(uint *)(iVar7 + -0x5c98) = (int)piVar2 + uVar15;
  *(uint *)((int)piVar2 + uVar15 + 4) = uVar6 | 1;
LAB_8001d588:
  return piVar2 + 2;
LAB_8001d374:
  iVar16 = *(int *)(iVar7 + -0x5c98);
  goto LAB_8001d378;
}


