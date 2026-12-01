/* 8001226c FUN_8001226c */

undefined4 FUN_8001226c(int param_1,uint param_2,undefined4 *param_3)

{
  undefined4 *puVar1;
  int *piVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  uint *puVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  char *local_30 [2];
  
  piVar2 = DAT_8002ac38;
  puVar1 = DAT_8002ac34;
  puVar6 = (uint *)*DAT_8002ac34;
  iVar7 = *DAT_8002ac38;
  if ((param_2 & 1) == 0) {
    iVar7 = FUN_80011ee8(*param_3,4);
    if (iVar7 < 0) {
      return 1;
    }
    puVar6 = (uint *)FUN_80022c74(param_3[1],0,0x10);
  }
  iVar8 = DAT_8002abbc + 0x7598;
  iVar9 = DAT_8002abbc + 0x75b0;
  iVar10 = DAT_8002abbc + 0x75a8;
LAB_80012324:
  do {
    while( true ) {
      FUN_8001729c(iVar8,puVar6);
      if (iVar7 == 4) {
        uVar5 = *puVar6;
        iVar4 = DAT_8002abbc + 0x75a0;
      }
      else if (iVar7 == 2) {
        uVar5 = (uint)*(ushort *)puVar6;
        iVar4 = iVar10;
      }
      else {
        uVar5 = (uint)*(byte *)puVar6;
        iVar4 = iVar9;
      }
      FUN_8001729c(iVar4,uVar5);
      iVar4 = FUN_8001bf04(DAT_8002abbc + 0x75c0);
      pcVar3 = DAT_8002ac40;
      if (iVar4 != 0) break;
      if (param_1 != 0) {
        iVar4 = iVar7;
LAB_80012440:
        puVar6 = (uint *)((int)puVar6 + iVar4);
      }
    }
    if ((iVar4 == 1) && (*DAT_8002ac40 == '-')) {
      if (param_1 != 0) {
        iVar4 = -iVar7;
        goto LAB_80012440;
      }
      goto LAB_80012324;
    }
    uVar5 = FUN_80022c74(DAT_8002ac40,local_30,0x10);
    if (local_30[0] == pcVar3) {
      *puVar1 = puVar6;
      goto LAB_80012410;
    }
    if (iVar7 == 4) {
      *puVar6 = uVar5;
    }
    else if (iVar7 == 2) {
      *(ushort *)puVar6 = (ushort)uVar5;
    }
    else {
      *(byte *)puVar6 = (byte)uVar5;
    }
    if (param_1 != 0) {
      puVar6 = (uint *)((int)puVar6 + iVar7);
    }
    if (local_30[0] == pcVar3) {
      *puVar1 = puVar6;
LAB_80012410:
      *piVar2 = iVar7;
      return 0;
    }
  } while( true );
}


