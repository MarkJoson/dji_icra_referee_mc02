/* 8001769c FUN_8001769c */

uint * FUN_8001769c(uint param_1,int param_2)

{
  undefined4 *puVar1;
  int iVar2;
  int iVar3;
  uint *puVar4;
  int iVar5;
  
  puVar1 = DAT_8002ad48;
  iVar2 = FUN_800184c0(*DAT_8002ad48);
  if (param_2 == 0) {
    puVar4 = (uint *)0x0;
  }
  else {
    puVar4 = (uint *)0x0;
    iVar5 = 1;
    do {
      if (iVar2 < iVar5) break;
      puVar4 = (uint *)FUN_80018488(*puVar1,iVar5);
      iVar5 = iVar5 + 1;
    } while (((param_1 & *puVar4) == 0) || (iVar3 = FUN_80016ed0(param_2,puVar4 + 2), iVar3 != 0));
  }
  return puVar4;
}


