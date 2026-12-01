/* 80023d50 FUN_80023d50 */

void FUN_80023d50(void)

{
  undefined4 uVar1;
  int iVar2;
  int *piVar3;
  int iVar4;
  int in_k0;
  int iVar5;
  
  iVar5 = in_k0;
  uVar1 = FUN_8001cf14(0x34);
  *(undefined4 *)(in_k0 + 0x20) = uVar1;
  iVar2 = 0;
  iVar4 = DAT_8002abbc + 0x3d40;
  do {
    piVar3 = (int *)(*(int *)(iVar5 + 0x20) + iVar2);
    iVar2 = iVar2 + 4;
    *piVar3 = iVar4;
  } while (iVar2 != 0x34);
  **(undefined4 **)(iVar5 + 0x20) = PTR_LAB_8002aed0;
  *(undefined **)(*(int *)(iVar5 + 0x20) + 0x20) = PTR_FUN_8002ad78;
  *(undefined **)(*(int *)(iVar5 + 0x20) + 0x24) = PTR_FUN_8002ad88;
  *(undefined **)(*(int *)(iVar5 + 0x20) + 0x2c) = PTR_FUN_8002ae3c;
  *(undefined **)(*(int *)(iVar5 + 0x20) + 0x28) = PTR_FUN_8002ac60;
  return;
}


