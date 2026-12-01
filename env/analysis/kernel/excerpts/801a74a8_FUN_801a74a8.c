/* 801a74a8 FUN_801a74a8 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_801a74a8(int param_1,int param_2)

{
  bool bVar1;
  char cVar2;
  char *pcVar3;
  int iVar4;
  uint uVar5;
  char *pcVar6;
  char cVar7;
  uint uVar8;
  int iVar9;
  int local_20 [2];
  
  pcVar3 = *(char **)(param_2 + 0x38);
  pcVar6 = &DAT_802d215c;
  cVar7 = *pcVar3;
  do {
    cVar2 = *pcVar6;
    pcVar3 = pcVar3 + 1;
    pcVar6 = pcVar6 + 1;
    if (cVar2 != cVar7) goto LAB_801a74f8;
    bVar1 = cVar7 != '\0';
    cVar7 = *pcVar3;
  } while (bVar1);
  cVar7 = cVar2;
LAB_801a74f8:
  if (cVar7 == cVar2) {
    _DAT_8038a2d4 = 1;
    iVar4 = FUN_8020c424(param_2,1);
    if (iVar4 < 1) {
      uVar8 = *(uint *)(param_2 + 0x1b4);
      iVar4 = FUN_801a6f14(param_1,uVar8,local_20);
      if (iVar4 == 0) {
        uVar5 = *(int *)(param_1 + 0x10) - 1;
        iVar4 = ((uVar5 + local_20[0] + (uVar5 & uVar8) & ~uVar5) - (uVar5 & uVar8)) + uVar8;
        if (iVar4 != 0) {
          iVar9 = (*(int *)(param_2 + 0x1b4) + *(int *)(param_2 + 0xc)) - iVar4;
          FUN_8027b198(&DAT_802e72e4,s_rootfs_data_802e7328,iVar4,iVar9);
          FUN_8009a208(param_1,s_rootfs_data_802e7328,0,iVar4,0,iVar9,0);
        }
      }
    }
  }
  pcVar3 = *(char **)(param_2 + 0x38);
  pcVar6 = s_firmware_802d2170;
  cVar7 = *pcVar3;
  do {
    cVar2 = *pcVar6;
    pcVar3 = pcVar3 + 1;
    pcVar6 = pcVar6 + 1;
    if (cVar2 != cVar7) goto LAB_801a75e4;
    bVar1 = cVar7 != '\0';
    cVar7 = *pcVar3;
  } while (bVar1);
  cVar7 = cVar2;
LAB_801a75e4:
  if (cVar7 == cVar2) {
    FUN_8020c424(param_2,2);
  }
  FUN_800c09c4(param_1,*(undefined4 *)(param_2 + 0x38),*(undefined4 *)(param_2 + 0x1b4),
               *(undefined4 *)(param_2 + 0xc));
  return;
}


