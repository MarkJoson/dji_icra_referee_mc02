/* 80012af0 FUN_80012af0 */

int FUN_80012af0(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  int iVar6;
  undefined4 uVar7;
  int iVar8;
  int iVar9;
  
  puVar1 = PTR_PTR_8002ac64;
  if (param_3 == 1) {
    iVar6 = 0;
    do {
      iVar5 = (**(code **)puVar1)(iVar6);
      puVar2 = PTR_PTR_8002ac64;
      if (iVar5 == 0) {
        FUN_8001729c(DAT_8002abbc + 0x790c,iVar6,0xfffc);
        return 0;
      }
      iVar5 = iVar6;
      while (iVar8 = (**(code **)puVar2)(iVar5), iVar8 != 0) {
        iVar5 = iVar5 + 1;
      }
      for (; iVar6 < iVar5; iVar6 = iVar6 + 1) {
        cVar4 = (**(code **)puVar2)(iVar6);
        FUN_80017204((int)cVar4);
      }
      FUN_80017204(10);
      iVar8 = FUN_8001743c();
      iVar6 = iVar5 + 1;
    } while (iVar8 == 0);
    FUN_80017250(DAT_8002abbc + 0x7904);
    iVar6 = 1;
  }
  else {
    iVar6 = 0;
    for (iVar5 = 1; iVar5 < param_3; iVar5 = iVar5 + 1) {
      uVar7 = *(undefined4 *)(param_4 + iVar5 * 4);
      iVar8 = -1;
      iVar9 = 0;
LAB_80012c7c:
      iVar3 = (**(code **)puVar1)(iVar9);
      puVar2 = PTR_PTR_8002ac64;
      if (iVar3 == 0) {
        if (iVar8 < 0) {
          FUN_8001730c(DAT_8002abbc + 0x7930,uVar7);
          iVar6 = iVar6 + 1;
        }
      }
      else {
        iVar3 = iVar9;
        while (iVar8 = (**(code **)puVar2)(iVar3), iVar8 != 0) {
          iVar3 = iVar3 + 1;
        }
        iVar8 = FUN_80012a1c(uVar7,iVar9);
        if (iVar8 < 0) goto code_r0x80012ce0;
        FUN_80017250(uVar7);
        FUN_80017204(0x3d);
        for (; iVar8 < iVar3; iVar8 = iVar8 + 1) {
          cVar4 = (**(code **)puVar2)(iVar8);
          FUN_80017204((int)cVar4);
        }
        FUN_80017204(10);
      }
    }
  }
  return iVar6;
code_r0x80012ce0:
  iVar9 = iVar3 + 1;
  goto LAB_80012c7c;
}


