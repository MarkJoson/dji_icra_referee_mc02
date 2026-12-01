/* 80011f80 FUN_80011f80 */

undefined4 FUN_80011f80(undefined4 param_1,uint param_2,int param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  byte *pbVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  byte *pbVar9;
  byte *pbVar10;
  byte *pbVar11;
  uint uVar12;
  byte local_40 [16];
  byte *local_30;
  byte *local_2c;
  
  iVar4 = *DAT_8002ac28;
  iVar8 = *(int *)PTR_DAT_8002ac2c;
  if (param_3 < 2) {
    FUN_80016a80();
    uVar1 = 1;
  }
  else {
    if ((param_2 & 1) == 0) {
      iVar4 = FUN_80011ee8(*param_4,4);
      if (iVar4 < 0) {
        return 1;
      }
      pbVar2 = (byte *)FUN_80022c74(param_4[1],0,0x10);
      uVar6 = iVar4 * iVar8;
      if (param_3 != 2) {
        iVar8 = FUN_80022c74(param_4[2],0,0x10);
        uVar6 = iVar4 * iVar8;
      }
    }
    else {
      uVar6 = iVar4 * iVar8;
      pbVar2 = (byte *)*DAT_8002ac24;
    }
    do {
      FUN_8001729c(DAT_8002abbc + 0x7598,pbVar2);
      uVar7 = 0x10;
      if (uVar6 < 0x11) {
        uVar7 = uVar6;
      }
      pbVar9 = local_40;
      pbVar10 = pbVar9;
      pbVar11 = pbVar9;
      local_30 = pbVar9;
      for (pbVar3 = pbVar2; (uint)((int)pbVar3 - (int)pbVar2) < uVar7; pbVar3 = pbVar3 + iVar4) {
        if (iVar4 == 4) {
          *(undefined4 *)pbVar9 = *(undefined4 *)pbVar3;
          local_2c = pbVar9 + 4;
          FUN_8001729c(DAT_8002abbc + 0x75a0);
          pbVar9 = local_2c;
        }
        else if (iVar4 == 2) {
          *(undefined2 *)pbVar10 = *(undefined2 *)pbVar3;
          local_2c = pbVar10 + 2;
          FUN_8001729c(DAT_8002abbc + 0x75a8);
          pbVar10 = local_2c;
        }
        else {
          *pbVar11 = *pbVar3;
          local_2c = pbVar11 + 1;
          FUN_8001729c(DAT_8002abbc + 0x75b0);
          pbVar11 = local_2c;
        }
      }
      FUN_80017250(DAT_8002abbc + 0x75b8);
      iVar5 = DAT_8002abb4 + -0x6a38;
      for (uVar12 = 0; uVar12 != uVar7; uVar12 = uVar12 + 1) {
        if (local_40[uVar12] - 0x20 < 0x5f) {
          FUN_8001729c(iVar5);
        }
        else {
          FUN_80017204(0x2e);
        }
      }
      FUN_80017204(10);
      iVar5 = FUN_8001743c();
      uVar6 = uVar6 - uVar12;
      if (iVar5 != 0) {
        uVar1 = 1;
        goto LAB_8001221c;
      }
      pbVar2 = pbVar3;
    } while (uVar6 != 0);
    uVar1 = 0;
LAB_8001221c:
    *DAT_8002ac24 = pbVar3;
    *(int *)PTR_DAT_8002ac2c = iVar8;
    *DAT_8002ac28 = iVar4;
  }
  return uVar1;
}


