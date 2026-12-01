/* 8020c424 FUN_8020c424 */

int FUN_8020c424(int param_1,undefined4 param_2)

{
  int iVar1;
  undefined4 *puVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int local_18 [2];
  
  iVar1 = FUN_801c9088(param_1,param_2,local_18,0);
  iVar5 = iVar1;
  if (0 < iVar1) {
    iVar5 = 0;
    if (local_18[0] == 0) {
      FUN_8028a7f4(s_drivers_mtd_mtdpart_c_802e7334,0x2d1);
      iVar5 = 0;
    }
    else {
      do {
        puVar2 = (undefined4 *)(local_18[0] + iVar5 * 0x20);
        uVar4 = *(uint *)(param_1 + 0x1b4) + puVar2[5];
        iVar3 = (uint)(uVar4 < *(uint *)(param_1 + 0x1b4)) + *(int *)(param_1 + 0x1b0) + puVar2[4];
        puVar2[4] = iVar3;
        puVar2[5] = uVar4;
        iVar5 = iVar5 + 1;
        FUN_8009a208(*(undefined4 *)(param_1 + 0x1a8),*puVar2,iVar3,uVar4,puVar2[2],puVar2[3],0);
      } while (iVar5 != iVar1);
      FUN_80187f04(local_18[0]);
    }
  }
  return iVar5;
}


