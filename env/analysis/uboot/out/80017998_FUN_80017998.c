/* 80017998 FUN_80017998 */

undefined4 FUN_80017998(void)

{
  char cVar1;
  undefined *puVar2;
  undefined4 uVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  int in_k0;
  undefined4 local_40 [2];
  char local_38 [24];
  undefined *local_20;
  undefined *local_1c;
  undefined *local_18;
  undefined *local_14;
  
  puVar2 = PTR_PTR_8002ad58;
  iVar5 = *(int *)(in_k0 + 0x14);
  *(int *)PTR_PTR_8002ad58 = *(int *)PTR_PTR_8002ad58 + iVar5;
  *(int *)(puVar2 + 4) = *(int *)(puVar2 + 4) + iVar5;
  *(int *)(puVar2 + 8) = *(int *)(puVar2 + 8) + iVar5;
  iVar5 = FUN_800181b4(0x34);
  *DAT_8002ad48 = iVar5;
  if (iVar5 == 0) {
    FUN_800170f4(2,DAT_8002abb4 + -0x7090);
    uVar3 = 0xffffffff;
  }
  else {
    FUN_80022610(local_40,0,0x34);
    pcVar4 = local_38;
    pcVar6 = (char *)(DAT_8002abb4 + -0x7068);
    do {
      cVar1 = *pcVar6;
      pcVar6 = pcVar6 + 1;
      *pcVar4 = cVar1;
      pcVar4 = pcVar4 + 1;
    } while (cVar1 != '\0');
    local_40[0] = 0x80000003;
    local_20 = PTR_FUN_8002ad40;
    local_1c = PTR_FUN_8002ad28;
    local_14 = PTR_FUN_8002ad30;
    local_18 = PTR_FUN_8002ad38;
    FUN_80017950(local_40);
    uVar3 = 0;
  }
  return uVar3;
}


