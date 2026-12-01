/* 80014d80 FUN_80014d80 */

/* WARNING: Removing unreachable block (ram,0x80014e2c) */
/* WARNING: Removing unreachable block (ram,0x80014e04) */
/* WARNING: Removing unreachable block (ram,0x80014df0) */
/* WARNING: Removing unreachable block (ram,0x80014e18) */
/* WARNING: Removing unreachable block (ram,0x80014e40) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_80014d80(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int *piVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  int iVar6;
  undefined2 *puVar7;
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int local_d0;
  int local_cc;
  int local_c8;
  int local_c4;
  int local_c0;
  int local_bc;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  uint local_40;
  uint local_3c;
  uint local_38;
  int local_34;
  uint local_30;
  uint local_2c;
  uint local_28;
  uint local_24 [2];
  
  FUN_80020760(&local_28,&local_2c,local_24,&local_38,&local_30);
  local_28 = local_28 / 1000000;
  local_2c = local_2c / 1000000;
  local_24[0] = local_24[0] / 1000000;
  local_38 = local_38 / 1000000;
  local_30 = local_30 / 1000000;
  if (param_3 == 1) {
    FUN_8001729c(DAT_8002abb4 + -0x7f1c);
    FUN_8001729c(DAT_8002abb4 + -0x7f04,local_28);
    FUN_8001729c(DAT_8002abb4 + -0x7ef4,local_2c);
    FUN_8001729c(DAT_8002abb4 + -0x7ee4,local_24[0]);
    FUN_8001729c(DAT_8002abb4 + -0x7ed4,local_38);
    FUN_8001729c(DAT_8002abb4 + -0x7ec4,local_30);
    iVar2 = DAT_8002abb4;
    FUN_80017250(DAT_8002abb4 + -0x7a50);
    local_34 = _DAT_bf01ffe0;
    if (_DAT_bf01ffe0 == 0x504c4c73) {
      FUN_80022634(&local_d0,0x9f01ffe4,0x18);
    }
    FUN_80017250(DAT_8002abb4 + -0x7eb4);
    FUN_80017250(DAT_8002abb4 + -0x7e88);
    FUN_80017250(DAT_8002abb4 + -0x7e5c);
    piVar5 = (int *)(DAT_8002abbc + 0x436c);
    iVar6 = 0;
    iVar10 = DAT_8002abb4 + -0x7e14;
    iVar11 = DAT_8002abb4 + -0x7e10;
    iVar9 = DAT_8002abb4 + -0x7a84;
    do {
      iVar6 = iVar6 + 1;
      FUN_8001729c(iVar10,iVar6);
      iVar4 = iVar11;
      if (local_34 == 0x504c4c73) {
        piVar1 = piVar5 + 5;
        if (local_30 == 0x19) {
          piVar1 = piVar5;
        }
        if ((((local_d0 == piVar5[-1]) && (local_cc == *piVar1)) && (local_c8 == piVar1[1])) &&
           (((local_c0 == piVar1[3] && (local_bc == piVar1[4])) &&
            (iVar4 = iVar9, local_c4 != piVar1[2])))) goto LAB_8001505c;
      }
      else {
LAB_8001505c:
        iVar4 = iVar11;
      }
      FUN_80017250(iVar4);
      FUN_8001729c(DAT_8002abb4 + -0x7e08,*(undefined2 *)(piVar5 + -3),
                   *(undefined2 *)((int)piVar5 + -10),*(undefined2 *)(piVar5 + -2),
                   *(undefined1 *)((int)piVar5 + -6));
      piVar5 = piVar5 + 0xd;
    } while (iVar6 != 0x6b);
    FUN_80017250(DAT_8002abb4 + -0x7df4);
    iVar6 = DAT_8002abb4;
    FUN_80017250(DAT_8002abb4 + -0x7dc8);
    FUN_8001729c(DAT_8002abb4 + -0x7dbc,0x9f01ffe0);
    FUN_8001729c(DAT_8002abb4 + -0x7d88,0x504c4c73,0x18);
    FUN_80017250(iVar2 + -0x7a50);
    FUN_80017250(iVar6 + -0x7dc8);
    FUN_80017250(DAT_8002abb4 + -0x7d54);
    FUN_80017250(DAT_8002abb4 + -0x7d20);
LAB_8001553c:
    FUN_80017250(iVar2 + -0x7a50);
    uVar3 = 0;
  }
  else {
    iVar2 = FUN_80022c74(*(undefined4 *)(param_4 + 4),0,10);
    uVar8 = iVar2 - 1;
    if (uVar8 < 0x6b) {
      FUN_8001729c(DAT_8002abb4 + -0x7cbc,iVar2);
      iVar6 = DAT_8002abbc + 0x4360;
      iVar2 = uVar8 * 0x34 + iVar6;
      local_50 = *(undefined4 *)(iVar2 + 8);
      if (local_30 == 0x19) {
        iVar2 = iVar2 + 0xc;
      }
      else {
        iVar2 = iVar2 + 0x20;
      }
      FUN_80022634(&local_4c,iVar2,0x14);
      puVar7 = (undefined2 *)(uVar8 * 0x34 + iVar6);
      FUN_8001729c(DAT_8002abb4 + -0x7f04,*puVar7);
      FUN_8001729c(DAT_8002abb4 + -0x7ef4,puVar7[1]);
      FUN_8001729c(DAT_8002abb4 + -0x7ee4,puVar7[2]);
      FUN_8001729c(DAT_8002abb4 + -0x7ed4,*(undefined1 *)(puVar7 + 3));
      iVar2 = DAT_8002abb4;
      FUN_80017250(DAT_8002abb4 + -0x7a50);
      FUN_80017250(DAT_8002abb4 + -0x7ca4);
      FUN_8001729c(DAT_8002abb4 + -0x7c94,local_50);
      FUN_8001729c(DAT_8002abb4 + -0x7c78,local_4c);
      FUN_8001729c(DAT_8002abb4 + -0x7c5c,local_48);
      FUN_8001729c(DAT_8002abb4 + -0x7c40,local_44);
      FUN_80017250(iVar2 + -0x7a50);
      FUN_8001729c(DAT_8002abb4 + -0x7c24,(local_40 & 0xfff) >> 6,0x40);
      FUN_8001729c(DAT_8002abb4 + -0x7c00,(local_3c & 0xfffff) >> 10,0x400);
      FUN_80017250(iVar2 + -0x7a50);
      FUN_800232a8(&local_d0,DAT_8002abb4 + -0x7ba0,0x9f010000,0x80800000,0x10000);
      iVar6 = FUN_8001c1f8(&local_d0,0);
      if (iVar6 < 0) {
        iVar2 = DAT_8002abb4 + -0x7bdc;
      }
      else {
        local_34 = 0x504c4c73;
        FUN_80022634(0x8080ffe0,&local_34,4);
        FUN_80022634(0x8080ffe4,&local_50,0x18);
        FUN_800232a8(&local_d0,DAT_8002abb4 + -0x7bb4,0x9f010000,0x10000,0x80800000,0x9f010000,
                     0x10000);
        iVar6 = FUN_8001c1f8(&local_d0,0);
        if (-1 < iVar6) {
          FUN_80017250(DAT_8002abb4 + -0x7dc8);
          FUN_80017250(DAT_8002abb4 + -0x7b50);
          FUN_80017250(iVar2 + -0x7a50);
          FUN_80017250(DAT_8002abb4 + -0x7aec);
          FUN_8001729c(DAT_8002abb4 + -0x7ab8,0xe);
          goto LAB_8001553c;
        }
        iVar2 = DAT_8002abb4 + -0x7b88;
      }
      FUN_8001730c(iVar2);
    }
    else {
      FUN_8001730c(DAT_8002abb4 + -0x7cec,0x6b);
    }
    uVar3 = 1;
  }
  return uVar3;
}


