/* 8001b7b0 FUN_8001b7b0 */

int FUN_8001b7b0(int param_1,int param_2,int *param_3)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar2 = DAT_8002abb4;
  iVar9 = 0;
  iVar8 = -5;
LAB_8001b810:
  iVar3 = *(int *)(iVar2 + -0x43d4);
LAB_8001b814:
  if (iVar3 != 0) {
    return iVar9;
  }
  if (param_2 < 1) {
    return iVar9;
  }
  if (*(int *)(iVar2 + -0x43f0) == 0) {
    iVar3 = 0x15;
LAB_8001b83c:
    iVar3 = iVar3 + -1;
    if (iVar3 == 0) goto LAB_8001ba24;
    iVar8 = FUN_8001b174();
    if (iVar8 != 0) {
      if (iVar8 == -5) goto LAB_8001ba2c;
      if (iVar8 == -4) {
        FUN_80017204(6);
        if (*(int *)(iVar2 + -0x43ec) == 2) {
          uVar6 = 0x15;
          if (*(int *)(iVar2 + -0x43d8) != 0) {
            uVar6 = 0x43;
          }
          FUN_80017204(uVar6);
          *(int *)(iVar2 + -0x43e8) = *(int *)(iVar2 + -0x43e8) + 1;
          iVar8 = FUN_8001b174();
          FUN_80017204(6);
        }
        *(undefined4 *)(iVar2 + -0x43d4) = 1;
        goto LAB_8001ba24;
      }
      iVar4 = *(int *)(iVar2 + -0x43d8);
LAB_8001b9f8:
      uVar6 = 0x15;
      if (iVar4 != 0) {
        uVar6 = 0x43;
      }
      FUN_80017204(uVar6);
      *(int *)(iVar2 + -0x43e8) = *(int *)(iVar2 + -0x43e8) + 1;
      goto LAB_8001b83c;
    }
    cVar1 = *(char *)(iVar2 + -0x43f8);
    if (cVar1 != *(char *)(iVar2 + -0x43f4)) {
      if (cVar1 != (char)(*(char *)(iVar2 + -0x43f4) + -1)) {
        iVar8 = -8;
        iVar4 = *(int *)(iVar2 + -0x43d8);
        goto LAB_8001b9f8;
      }
      FUN_80017204(6);
      goto LAB_8001b83c;
    }
    *(undefined4 *)(iVar2 + -0x43d0) = 1;
    *(char *)(iVar2 + -0x43f4) = cVar1 + '\x01';
    if (*(int *)(iVar2 + -0x43ec) == 1) {
      iVar3 = *(int *)(iVar2 + -0x43fc);
    }
    else {
      if (*(int *)(iVar2 + -0x43cc) != 0) {
        uVar7 = *(uint *)(iVar2 + -0x43cc);
        goto LAB_8001b898;
      }
      iVar3 = *(int *)(iVar2 + -0x43fc);
    }
    iVar4 = iVar3 + *(int *)(iVar2 + -0x43f0);
    if (((*(char *)(iVar4 + -1) == '\x1a') && (*(char *)(iVar4 + -2) == '\x1a')) &&
       (*(char *)(iVar4 + -3) == '\x1a')) {
      while ((iVar4 = *(int *)(iVar2 + -0x43f0), iVar4 != 0 &&
             (*(char *)(iVar3 + iVar4 + -1) == '\x1a'))) {
        *(int *)(iVar2 + -0x43f0) = iVar4 + -1;
      }
    }
    if (*(int *)(iVar2 + -0x43ec) == 1) {
      iVar3 = *(int *)(iVar2 + -0x43d4);
      goto LAB_8001ba4c;
    }
    uVar7 = *(uint *)(iVar2 + -0x43cc);
LAB_8001b898:
    if (uVar7 == 0) {
      iVar3 = *(int *)(iVar2 + -0x43d4);
    }
    else {
      uVar5 = *(int *)(iVar2 + -0x43f0) + *(int *)(iVar2 + -0x43c8);
      *(uint *)(iVar2 + -0x43c8) = uVar5;
      if (uVar7 < uVar5) {
        *(uint *)(iVar2 + -0x43f0) = (uVar7 + *(int *)(iVar2 + -0x43f0)) - uVar5;
      }
      iVar3 = *(int *)(iVar2 + -0x43d4);
    }
  }
  else {
    iVar3 = *(int *)(iVar2 + -0x43d4);
  }
  goto LAB_8001ba4c;
LAB_8001ba24:
  if (iVar8 < 0) {
LAB_8001ba2c:
    *param_3 = iVar8;
    *(undefined4 *)(DAT_8002abb4 + -0x43f0) = 0xffffffff;
    return iVar9;
  }
  iVar3 = *(int *)(iVar2 + -0x43d4);
LAB_8001ba4c:
  if (iVar3 == 0) goto code_r0x8001ba54;
  iVar3 = *(int *)(iVar2 + -0x43d4);
  goto LAB_8001b814;
code_r0x8001ba54:
  iVar3 = *(int *)(iVar2 + -0x43f0);
  if (param_2 <= *(int *)(iVar2 + -0x43f0)) {
    iVar3 = param_2;
  }
  FUN_80022634(param_1,*(undefined4 *)(iVar2 + -0x43fc),iVar3);
  param_2 = param_2 - iVar3;
  param_1 = param_1 + iVar3;
  iVar9 = iVar9 + iVar3;
  *(int *)(iVar2 + -0x43f0) = *(int *)(iVar2 + -0x43f0) - iVar3;
  *(int *)(iVar2 + -0x43fc) = *(int *)(iVar2 + -0x43fc) + iVar3;
  goto LAB_8001b810;
}


