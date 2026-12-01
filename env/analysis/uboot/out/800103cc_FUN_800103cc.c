/* 800103cc FUN_800103cc */

void FUN_800103cc(void)

{
  char cVar1;
  int iVar2;
  char *pcVar3;
  int iVar4;
  int iVar5;
  char *pcVar6;
  int iVar7;
  int in_k0;
  char local_118 [8];
  char acStack_110 [252];
  
  iVar2 = DAT_8002abbc;
  if ((*(uint *)(in_k0 + 4) & 4) == 0) {
    return;
  }
  pcVar3 = (char *)FUN_800134dc(DAT_8002abbc + 0x6c10);
  if (pcVar3 == (char *)0x0) {
    iVar5 = DAT_8002abbc + 0x6c1c;
    pcVar3 = local_118;
  }
  else {
    iVar4 = FUN_800226f8(pcVar3,DAT_8002abbc + 0x6c1c);
    if (iVar4 == 0) {
      FUN_800100f0(local_118,pcVar3);
      FUN_80022490(local_118,DAT_8002abbc + 0x6c28);
      goto LAB_80010508;
    }
    iVar5 = FUN_80022514(iVar4,0x20);
    iVar4 = (iVar4 - (int)pcVar3) + 8;
    if (iVar4 != 0) {
      pcVar6 = local_118;
      iVar7 = iVar4;
      do {
        cVar1 = *pcVar3;
        iVar7 = iVar7 + -1;
        *pcVar6 = cVar1;
        pcVar6 = pcVar6 + 1;
        if (cVar1 == '\0') break;
        pcVar3 = pcVar3 + 1;
      } while (iVar7 != 0);
    }
    if (iVar5 == 0) {
      local_118[iVar4] = '\0';
      goto LAB_80010508;
    }
    pcVar3 = local_118 + iVar4;
  }
  FUN_800100f0(pcVar3,iVar5);
LAB_80010508:
  FUN_80013484(iVar2 + 0x6c10,local_118);
  return;
}


