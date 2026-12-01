/* 80018254 FUN_80018254 */

/* WARNING: Removing unreachable block (ram,0x800182ec) */
/* WARNING: Removing unreachable block (ram,0x80018320) */

undefined4 FUN_80018254(int *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  
  iVar1 = *param_1;
  iVar3 = *(int *)(iVar1 + 0x14);
  if (param_3 == iVar3 + 1) {
    param_3 = 0;
    iVar2 = *(int *)(iVar1 + 0xc);
  }
  else {
    if (iVar3 < param_3) {
      return 0;
    }
    iVar2 = *(int *)(iVar1 + 0xc);
  }
  if (iVar2 <= iVar3) {
    iVar4 = -param_4;
    if (iVar4 == 0) {
      iVar4 = (iVar2 * (*(int *)(iVar1 + 4) + 100)) / 100;
      if (iVar4 < *(int *)(iVar1 + 8)) {
        iVar4 = *(int *)(iVar1 + 8);
      }
    }
    else if (iVar4 < 0) {
      iVar4 = (iVar2 * (*(int *)(iVar1 + 4) + 100)) / 100;
      if (iVar4 < *(int *)(iVar1 + 8)) {
        iVar4 = *(int *)(iVar1 + 8);
      }
      iVar4 = iVar4 + param_4;
    }
    iVar1 = FUN_800180f4(param_1,(iVar2 + iVar4) * *(int *)(iVar1 + 0x10) + 0x1c);
    if (iVar1 == 0) {
      return 0;
    }
    *(int *)(*param_1 + 0xc) = *(int *)(*param_1 + 0xc) + iVar4;
  }
  iVar1 = *param_1;
  if (param_3 == -1) {
    param_3 = 1;
    if (iVar3 != 0) {
      iVar2 = *(int *)(iVar1 + 0x10);
      goto LAB_800183bc;
    }
    iVar2 = *(int *)(iVar1 + 0x10);
LAB_80018398:
    iVar1 = iVar2 * iVar3 + iVar1 + 0x18;
    if (param_2 != 0) {
      iVar2 = iVar2 * param_4;
      pcVar5 = (code *)PTR_FUN_8002ac9c;
      goto LAB_80018428;
    }
  }
  else {
    iVar2 = *(int *)(iVar1 + 0x10);
    if (param_3 == 0) goto LAB_80018398;
LAB_800183bc:
    iVar4 = param_3 + -1;
    FUN_80022660(iVar2 * (iVar4 + param_4) + iVar1 + 0x18,iVar2 * iVar4 + iVar1 + 0x18,
                 ((iVar3 + 1) - param_3) * iVar2);
    iVar2 = *(int *)(*param_1 + 0x10);
    iVar1 = iVar2 * iVar4 + *param_1 + 0x18;
    if (param_2 != 0) {
      iVar2 = iVar2 * param_4;
      pcVar5 = (code *)PTR_FUN_8002abf4;
      goto LAB_80018428;
    }
  }
  param_2 = 0;
  iVar2 = iVar2 * param_4;
  pcVar5 = (code *)PTR_FUN_8002ac00;
LAB_80018428:
  (*pcVar5)(iVar1,param_2,iVar2);
  *(int *)(*param_1 + 0x14) = *(int *)(*param_1 + 0x14) + param_4;
  return 1;
}


