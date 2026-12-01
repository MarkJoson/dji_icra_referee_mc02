/* 80017794 FUN_80017794 */

undefined4 FUN_80017794(void)

{
  undefined *puVar1;
  int iVar2;
  uint *puVar3;
  uint *puVar4;
  undefined4 *puVar5;
  undefined4 uVar6;
  uint *puVar7;
  uint *puVar8;
  int iVar9;
  int in_k0;
  
  puVar5 = DAT_8002ad48;
  iVar2 = FUN_800184c0(*DAT_8002ad48);
  puVar7 = (uint *)0x0;
  if ((*(uint *)(in_k0 + 4) & 4) != 0) {
    puVar7 = (uint *)FUN_8001769c(2,DAT_8002abb4 + -0x7098);
  }
  puVar8 = (uint *)0x0;
  for (iVar9 = 1; iVar9 <= iVar2; iVar9 = iVar9 + 1) {
    if (puVar8 == (uint *)0x0) {
      uVar6 = *puVar5;
    }
    else {
      if (puVar7 != (uint *)0x0) goto LAB_80017878;
      uVar6 = *puVar5;
    }
    puVar3 = (uint *)FUN_80018488(uVar6,iVar9);
    puVar4 = puVar3;
    if (puVar8 != (uint *)0x0) {
      puVar4 = puVar8;
    }
    if ((*puVar3 & 1) != 0) {
      puVar8 = puVar4;
    }
    puVar4 = puVar3;
    if (puVar7 != (uint *)0x0) {
      puVar4 = puVar7;
    }
    if ((*puVar3 & 2) != 0) {
      puVar7 = puVar4;
    }
  }
  if (puVar7 != (uint *)0x0) {
LAB_80017878:
    FUN_80016efc(1,puVar7);
    FUN_80016efc(2,puVar7);
  }
  if (puVar8 != (uint *)0x0) {
    FUN_80016efc(0,puVar8);
  }
  *(uint *)(in_k0 + 4) = *(uint *)(in_k0 + 4) | 2;
  puVar1 = PTR_PTR_8002ad58;
  iVar2 = DAT_8002ad20;
  iVar9 = 0;
  puVar5 = (undefined4 *)PTR_PTR_8002ad58;
  do {
    FUN_80013484(*puVar5,*(int *)(iVar2 + iVar9) + 8);
    iVar9 = iVar9 + 4;
    puVar5 = (undefined4 *)(puVar1 + iVar9);
  } while (iVar9 != 0xc);
  return 0;
}


