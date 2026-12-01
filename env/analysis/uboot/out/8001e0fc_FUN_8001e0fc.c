/* 8001e0fc FUN_8001e0fc */

void FUN_8001e0fc(int *param_1,int param_2)

{
  int *piVar1;
  uint uVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  undefined1 uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  code *pcVar11;
  undefined1 auStack_38 [24];
  
  param_1[1] = param_1[1] | 1;
  iVar9 = *param_1;
  uVar2 = FUN_800206b4();
  *(uint *)(iVar9 + 0x2c) = uVar2 >> 1;
  param_1[5] = param_2 + 0x7fff0000;
  *DAT_8002ae00 = (int)DAT_8002ad18 - param_2;
  piVar1 = DAT_8002ad18;
  piVar3 = (int *)PTR_PTR_8002ad14;
  while (piVar3 != piVar1) {
    piVar3[3] = piVar3[3] + param_1[5];
    *piVar3 = *piVar3 + param_1[5];
    if (piVar3[4] == 0) {
      iVar8 = piVar3[5];
    }
    else {
      piVar3[4] = piVar3[4] + param_1[5];
      iVar8 = piVar3[5];
    }
    if (iVar8 == 0) {
      piVar3 = piVar3 + 6;
    }
    else {
      piVar3[5] = iVar8 + param_1[5];
      piVar3 = piVar3 + 6;
    }
  }
  *(int *)PTR_PTR_8002ac68 = *(int *)PTR_PTR_8002ac68 + param_1[5];
  *(undefined4 *)(iVar9 + 0x20) = 0x9f000000;
  uVar4 = FUN_8001fc30();
  *(undefined4 *)(iVar9 + 0x24) = uVar4;
  *(undefined4 *)(iVar9 + 0x28) = 0;
  iVar8 = param_1[5];
  *(undefined1 **)(DAT_8002abb4 + -0x437c) = &LAB_80010000 + iVar8;
  iVar8 = iVar8 + 0x7ff80000;
  *(int *)(DAT_8002abb4 + -0x4378) = iVar8;
  *(int *)(DAT_8002abb4 + -0x4380) = iVar8;
  FUN_80022610(iVar8,0,0x90000);
  FUN_8001cb60();
  FUN_80017bd0();
  uVar4 = FUN_8001ee3c(DAT_8002abbc + 0x79e4);
  *(undefined4 *)(iVar9 + 4) = uVar4;
  FUN_80017998();
  FUN_80023d50();
  FUN_80017794();
  iVar8 = FUN_800134dc(DAT_8002abbc + 0x79ec);
  if (iVar8 != 0) {
    uVar4 = FUN_80022c74(iVar8,0,0x10);
    *(undefined4 *)PTR_DAT_8002abfc = uVar4;
  }
  iVar8 = DAT_8002abbc;
  iVar5 = FUN_800134dc(DAT_8002abbc + 0x79dc);
  if ((iVar5 == 0) || (iVar6 = FUN_80022544(iVar5), iVar6 != 0x11)) {
    FUN_800205c4(iVar9 + 8);
    iVar6 = 0;
    iVar10 = DAT_8002abb4 + -0x6a3c;
    iVar5 = iVar9;
    do {
      uVar4 = 0;
      if (iVar6 != 5) {
        uVar4 = 0x3a;
      }
      FUN_800232a8(auStack_38 + iVar6 * 3,iVar10,*(undefined1 *)(iVar5 + 8),uVar4);
      iVar6 = iVar6 + 1;
      iVar5 = iVar9 + iVar6;
    } while (iVar6 != 6);
    FUN_80013484(iVar8 + 0x79dc,auStack_38);
    pcVar11 = (code *)PTR_FUN_8002ae20;
  }
  else {
    iVar8 = 0;
    do {
      uVar7 = FUN_80022c74(iVar8 * 3 + iVar5,0,0x10);
      iVar6 = iVar9 + iVar8;
      iVar8 = iVar8 + 1;
      *(undefined1 *)(iVar6 + 8) = uVar7;
    } while (iVar8 != 6);
    pcVar11 = (code *)PTR_FUN_8002ae20;
  }
  do {
    (*pcVar11)();
    pcVar11 = DAT_8002ae28;
  } while( true );
}


