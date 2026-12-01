/* 8001bf04 FUN_8001bf04 */

int FUN_8001bf04(int param_1)

{
  char *pcVar1;
  uint uVar2;
  char cVar4;
  char *pcVar3;
  int iVar5;
  int iVar6;
  int iVar7;
  uint local_30;
  int local_2c;
  
  local_2c = 0;
  if (param_1 == 0) {
    local_30 = 0;
  }
  else {
    uVar2 = FUN_80022544();
    FUN_80017250(param_1);
    local_30 = uVar2;
  }
  uVar2 = local_30;
  pcVar1 = DAT_8002ac40;
  iVar6 = DAT_8002abb4 + -0x5f00;
  iVar7 = DAT_8002abb4 + -0x5ef4;
  pcVar3 = DAT_8002ac40;
LAB_8001bfa4:
  cVar4 = FUN_800171a4();
  iVar5 = (int)cVar4;
  if (iVar5 == 10) {
    *pcVar3 = '\0';
LAB_8001c034:
    FUN_80017250(DAT_8002abb4 + -0x6bc8);
    return (int)pcVar3 - (int)pcVar1;
  }
  if (iVar5 < 0xb) {
    if (iVar5 == 3) {
      *pcVar1 = '\0';
      return -1;
    }
    if (iVar5 != 8) goto code_r0x8001bfe4;
LAB_8001c108:
    if (local_2c != 0) {
      pcVar3 = (char *)FUN_8001bda0(pcVar3,&local_30,&local_2c,uVar2);
    }
    goto LAB_8001bfa4;
  }
  if (iVar5 == 0x15) {
    for (; (int)uVar2 < (int)local_30; local_30 = local_30 - 1) {
      FUN_80017250(iVar7);
    }
    local_2c = 0;
    pcVar3 = DAT_8002ac40;
    goto LAB_8001bfa4;
  }
  if (iVar5 < 0x16) {
    if (iVar5 != 0xd) goto LAB_8001c138;
    *pcVar3 = '\0';
    goto LAB_8001c034;
  }
  if (iVar5 == 0x17) {
    if (local_2c != 0) {
      pcVar3 = (char *)FUN_8001bda0(pcVar3,&local_30,&local_2c,uVar2);
    }
    for (; (0 < local_2c && (*pcVar3 != ' '));
        pcVar3 = (char *)FUN_8001bda0(pcVar3,&local_30,&local_2c,uVar2)) {
    }
    goto LAB_8001bfa4;
  }
  if (iVar5 == 0x7f) goto LAB_8001c108;
LAB_8001c138:
  if (local_2c < 0x3fe) {
    if (iVar5 == 9) {
      FUN_80017250(iVar6 + (local_30 & 7));
      local_30 = (local_30 - (local_30 & 7)) + 8;
    }
    else {
      local_30 = local_30 + 1;
      FUN_80017204(iVar5);
    }
    *pcVar3 = cVar4;
    local_2c = local_2c + 1;
    pcVar3 = pcVar3 + 1;
  }
  else {
    FUN_80017204(7);
  }
  goto LAB_8001bfa4;
code_r0x8001bfe4:
  if (iVar5 == 0) goto LAB_8001bfa4;
  goto LAB_8001c138;
}


