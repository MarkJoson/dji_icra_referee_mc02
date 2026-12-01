/* 800138e8 FUN_800138e8 */

undefined4 FUN_800138e8(undefined4 param_1,char *param_2,char *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  undefined4 uVar5;
  char cVar6;
  uint uVar7;
  undefined4 *puVar8;
  undefined4 *puVar9;
  
  iVar1 = FUN_80022544();
  puVar8 = (undefined4 *)(PTR_PTR_8002ac8c + 0x68);
  puVar9 = (undefined4 *)PTR_PTR_8002ac8c;
  while ((iVar2 = FUN_800135f0(param_1,*puVar9,iVar1), iVar2 != 0 ||
         (iVar2 = FUN_80022544(*puVar9), iVar1 != iVar2))) {
    puVar9 = puVar9 + 2;
    if (puVar9 == puVar8) {
      FUN_8001730c(DAT_8002abbc + 0x7c38,param_1);
      return 0;
    }
  }
  uVar7 = puVar9[1];
  if (param_4 != 0) {
    FUN_80013620(param_2,param_4);
    FUN_80013620(param_3,param_4);
    if (uVar7 < 6) {
                    /* WARNING: Could not recover jumptable at 0x80013b0c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      uVar5 = (*(code *)(&_gp_1 + *(int *)(DAT_8002abbc + 0x4318 + uVar7 * 4)))();
      return uVar5;
    }
    return 0;
  }
  if (*param_2 == '*') {
    param_2 = (char *)FUN_80022c74(param_2 + 1,0,0x10);
    cVar6 = *param_3;
  }
  else {
    cVar6 = *param_3;
  }
  if (cVar6 == '*') {
    param_3 = (char *)FUN_80022c74(param_3 + 1,0,0x10);
  }
  uVar3 = FUN_80022544(param_2);
  uVar4 = FUN_80022544(param_3);
  if (uVar4 <= uVar3) {
    uVar3 = uVar4;
  }
  FUN_800135f0(param_2,param_3,uVar3);
  if (uVar7 < 6) {
                    /* WARNING: Could not recover jumptable at 0x80013a74. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar5 = (*(code *)(&_gp_1 + *(int *)(DAT_8002abbc + 0x4300 + uVar7 * 4)))();
    return uVar5;
  }
  return 0;
}


