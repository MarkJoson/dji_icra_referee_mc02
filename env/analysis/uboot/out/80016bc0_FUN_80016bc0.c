/* 80016bc0 FUN_80016bc0 */

undefined4 FUN_80016bc0(undefined4 param_1,undefined4 param_2,int param_3,undefined4 *param_4)

{
  uint uVar1;
  int iVar2;
  undefined4 *puVar3;
  undefined4 *puVar4;
  undefined4 uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  undefined4 *puVar11;
  undefined4 *puVar12;
  int aiStack_238 [128];
  
  if (param_3 == 1) {
    iVar8 = DAT_8002ad18 - (int)PTR_PTR_8002ad14 >> 3;
    iVar6 = iVar8 * -0x55555555;
    puVar3 = (undefined4 *)((int)aiStack_238 + (0x200 - (iVar8 * -0x55555554 + 10U & 0xfffffff8)));
    for (iVar8 = 0; iVar8 < iVar6; iVar8 = iVar8 + 1) {
      puVar3[iVar8] = PTR_PTR_8002ad14 + iVar8 * 0x18;
    }
    uVar7 = 0;
    iVar8 = iVar6;
    do {
      iVar8 = iVar8 + -1;
      if (iVar8 < 1) break;
      iVar9 = 0;
      iVar10 = 0;
      puVar12 = puVar3;
      do {
        puVar11 = (undefined4 *)*puVar12;
        uVar5 = *puVar11;
        uVar1 = FUN_80022544(uVar5);
        if (uVar7 <= uVar1) {
          uVar7 = FUN_80022544(uVar5);
        }
        iVar10 = iVar10 + 1;
        puVar4 = (undefined4 *)puVar12[1];
        iVar2 = FUN_80016220(*puVar11,*puVar4);
        if (0 < iVar2) {
          *puVar12 = puVar4;
          puVar12[1] = puVar11;
          iVar9 = iVar9 + 1;
        }
        puVar12 = puVar12 + 1;
      } while (iVar10 != iVar8);
    } while (iVar9 != 0);
    iVar10 = DAT_8002abb4 + -0x72a4;
    for (iVar8 = 0; iVar8 < iVar6; iVar8 = iVar8 + 1) {
      iVar2 = ((undefined4 *)puVar3[iVar8])[4];
      uVar5 = *(undefined4 *)puVar3[iVar8];
      iVar9 = FUN_8001743c();
      if (iVar9 != 0) {
        return 1;
      }
      if (iVar2 != 0) {
        FUN_8001729c(iVar10,uVar7,uVar5);
        FUN_80017250(iVar2);
      }
    }
    FUN_80017250(DAT_8002abb4 + -0x7a50);
    uVar5 = 0;
  }
  else {
    uVar5 = 0;
    iVar8 = DAT_8002abb4 + -0x7274;
    iVar10 = DAT_8002abb4 + -0x729c;
    for (iVar6 = 1; param_4 = param_4 + 1, iVar6 < param_3; iVar6 = iVar6 + 1) {
      puVar3 = (undefined4 *)FUN_80016ab4(*param_4);
      if (puVar3 == (undefined4 *)0x0) {
        FUN_8001729c(iVar8,*param_4);
        uVar5 = 1;
      }
      else {
        FUN_80017250(*puVar3);
        FUN_80017204(0x20);
        if (puVar3[5] == 0) {
          FUN_80017250(iVar10);
          uVar5 = 1;
        }
        else {
          FUN_80017250();
        }
        FUN_80017204(10);
      }
    }
  }
  return uVar5;
}


