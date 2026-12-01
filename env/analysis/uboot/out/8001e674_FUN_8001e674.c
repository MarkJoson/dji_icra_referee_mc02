/* 8001e674 FUN_8001e674 */

void FUN_8001e674(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = DAT_8002abb4;
  if (*(int *)(DAT_8002abb4 + -0x4364) < 0x1ff) {
    iVar3 = *(int *)(DAT_8002abb4 + -0x4370);
    *(int *)(*(int *)(DAT_8002abb4 + -0x436c) + *(int *)(DAT_8002abb4 + -0x4364) * 4) = iVar3;
    FUN_8001e650(iVar3,param_1);
    iVar2 = FUN_80022544(param_1);
    FUN_8001e650(iVar3 + iVar2,DAT_8002abbc + 0x6c30);
    iVar3 = iVar3 + iVar2 + 1;
    *(int *)(iVar1 + -0x4370) = iVar3;
    FUN_8001e650(iVar3,param_2);
    iVar2 = FUN_80022544(param_2);
    *(int *)(iVar1 + -0x4370) = iVar3 + iVar2 + 1;
    iVar2 = *(int *)(iVar1 + -0x4364) + 1;
    *(int *)(iVar1 + -0x4364) = iVar2;
    *(undefined4 *)(*(int *)(iVar1 + -0x436c) + iVar2 * 4) = 0;
  }
  return;
}


