/* 8001ccc4 FUN_8001ccc4 */

void FUN_8001ccc4(int param_1)

{
  bool bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  
  iVar4 = DAT_8002abb4;
  iVar2 = param_1 + -8;
  if (param_1 == 0) {
    return;
  }
  uVar3 = *(uint *)(param_1 + -4) & 0xfffffffe;
  iVar7 = iVar2 + uVar3;
  uVar8 = *(uint *)(iVar7 + 4) & 0xfffffffc;
  iVar6 = DAT_8002abb4 + -0x5ca0;
  uVar9 = *(uint *)(param_1 + -4) & 1;
  if (iVar7 == *(int *)(DAT_8002abb4 + -0x5c98)) {
    uVar8 = uVar8 + uVar3;
    if (uVar9 == 0) {
      iVar2 = iVar2 - *(int *)(param_1 + -8);
      uVar8 = uVar8 + *(int *)(param_1 + -8);
      iVar6 = *(int *)(iVar2 + 0xc);
      iVar7 = *(int *)(iVar2 + 8);
      *(int *)(iVar7 + 0xc) = iVar6;
      *(int *)(iVar6 + 8) = iVar7;
    }
    *(uint *)(iVar2 + 4) = uVar8 | 1;
    *(int *)(iVar4 + -0x5c98) = iVar2;
    if (uVar8 < *(uint *)(DAT_8002abb4 + -0x5ee8)) {
      return;
    }
    FUN_8001cba0(*(undefined4 *)(DAT_8002abb4 + -0x438c));
    return;
  }
  *(uint *)(iVar7 + 4) = uVar8;
  bVar1 = false;
  if (uVar9 == 0) {
    iVar2 = iVar2 - *(int *)(param_1 + -8);
    uVar3 = uVar3 + *(int *)(param_1 + -8);
    iVar5 = *(int *)(iVar2 + 8);
    if (iVar5 == DAT_8002abb4 + -0x5c98) {
      bVar1 = true;
    }
    else {
      iVar10 = *(int *)(iVar2 + 0xc);
      *(int *)(iVar5 + 0xc) = iVar10;
      *(int *)(iVar10 + 8) = iVar5;
    }
  }
  if ((*(uint *)(iVar7 + uVar8 + 4) & 1) == 0) {
    uVar3 = uVar3 + uVar8;
    iVar5 = *(int *)(iVar7 + 8);
    if (bVar1) {
      iVar7 = *(int *)(iVar7 + 0xc);
    }
    else {
      if (iVar5 == DAT_8002abb4 + -0x5c98) {
        *(int *)(iVar4 + -0x5c8c) = iVar2;
        *(int *)(iVar4 + -0x5c90) = iVar2;
        *(int *)(iVar2 + 0xc) = iVar5;
        *(int *)(iVar2 + 8) = iVar5;
        bVar1 = true;
        goto LAB_8001cde8;
      }
      iVar7 = *(int *)(iVar7 + 0xc);
    }
    *(int *)(iVar5 + 0xc) = iVar7;
    *(int *)(iVar7 + 8) = iVar5;
  }
LAB_8001cde8:
  *(uint *)(iVar2 + 4) = uVar3 | 1;
  *(uint *)(iVar2 + uVar3) = uVar3;
  if (!bVar1) {
    uVar8 = uVar3 >> 9;
    if (uVar3 < 0x200) {
      *(uint *)(iVar4 + -0x5c9c) =
           1 << ((int)(uVar3 >> 3) >> 2 & 0x1fU) | *(uint *)(iVar4 + -0x5c9c);
      iVar6 = iVar6 + (uVar3 >> 3) * 8;
      iVar4 = *(int *)(iVar6 + 8);
      *(int *)(iVar2 + 0xc) = iVar6;
      *(int *)(iVar2 + 8) = iVar4;
      *(int *)(iVar6 + 8) = iVar2;
      *(int *)(iVar4 + 0xc) = iVar2;
      return;
    }
    if (uVar8 < 5) {
      iVar7 = (uVar3 >> 6) + 0x38;
    }
    else if (uVar8 < 0x15) {
      iVar7 = uVar8 + 0x5b;
    }
    else if (uVar8 < 0x55) {
      iVar7 = (uVar3 >> 0xc) + 0x6e;
    }
    else if (uVar8 < 0x155) {
      iVar7 = (uVar3 >> 0xf) + 0x77;
    }
    else {
      iVar7 = 0x7e;
      if (uVar8 < 0x555) {
        iVar7 = (uVar3 >> 0x12) + 0x7c;
      }
    }
    iVar6 = iVar6 + iVar7 * 8;
    iVar5 = *(int *)(iVar6 + 8);
    if (iVar5 == iVar6) {
      *(uint *)(iVar4 + -0x5c9c) = 1 << (iVar7 >> 2 & 0x1fU) | *(uint *)(iVar4 + -0x5c9c);
      iVar4 = iVar5;
    }
    else {
      do {
        if ((*(uint *)(iVar5 + 4) & 0xfffffffc) <= uVar3) {
          iVar4 = *(int *)(iVar5 + 0xc);
          goto LAB_8001cefc;
        }
        iVar5 = *(int *)(iVar5 + 8);
      } while (iVar5 != iVar6);
      iVar4 = *(int *)(iVar5 + 0xc);
    }
LAB_8001cefc:
    *(int *)(iVar2 + 0xc) = iVar4;
    *(int *)(iVar2 + 8) = iVar5;
    *(int *)(iVar4 + 8) = iVar2;
    *(int *)(iVar5 + 0xc) = iVar2;
  }
  return;
}


