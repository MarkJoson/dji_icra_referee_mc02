/* 800229f0 FUN_800229f0 */

char * FUN_800229f0(char *param_1,uint param_2,uint param_3,int param_4,int param_5,uint param_6)

{
  char *pcVar1;
  int iVar3;
  int iVar2;
  char cVar4;
  char cVar5;
  int iVar6;
  uint uVar7;
  char acStack_49 [73];
  
  if ((param_6 & 0x40) == 0) {
    iVar6 = DAT_8002abb4 + -0x666c;
  }
  else {
    iVar6 = DAT_8002abb4 + -0x6644;
  }
  if ((param_6 & 0x10) != 0) {
    param_6 = param_6 & 0xfffffffe;
  }
  if (param_3 - 2 < 0x23) {
    cVar5 = '0';
    if ((param_6 & 1) == 0) {
      cVar5 = ' ';
    }
    cVar4 = '\0';
    if ((param_6 & 2) != 0) {
      if ((int)param_2 < 0) {
        param_2 = -param_2;
        param_4 = param_4 + -1;
        cVar4 = '-';
      }
      else if ((param_6 & 4) == 0) {
        if ((param_6 & 8) != 0) {
          param_4 = param_4 + -1;
          cVar4 = ' ';
        }
      }
      else {
        param_4 = param_4 + -1;
        cVar4 = '+';
      }
    }
    if ((param_6 & 0x20) != 0) {
      if (param_3 == 0x10) {
        param_4 = param_4 + -2;
      }
      else {
        param_4 = param_4 - (uint)(param_3 == 8);
      }
    }
    if (param_2 == 0) {
      acStack_49[1] = 0x30;
      iVar2 = 1;
    }
    else {
      iVar3 = 0;
      do {
        iVar2 = iVar3 + 1;
        uVar7 = param_2 / param_3;
        if (param_3 == 0) {
          trap(7);
        }
        acStack_49[iVar3 + 1] = *(char *)(iVar6 + param_2 % param_3);
        iVar3 = iVar2;
        param_2 = uVar7;
      } while (uVar7 != 0);
    }
    if (param_5 <= iVar2) {
      param_5 = iVar2;
    }
    param_4 = param_4 - param_5;
    if ((param_6 & 0x11) == 0) {
      pcVar1 = param_1;
      while (0 < (int)(param_1 + (param_4 - (int)pcVar1))) {
        *pcVar1 = ' ';
        pcVar1 = pcVar1 + 1;
      }
      iVar3 = 0;
      if (-1 < param_4) {
        iVar3 = param_4;
      }
      param_1 = param_1 + iVar3;
      param_4 = (param_4 + -1) - iVar3;
    }
    if (cVar4 != '\0') {
      *param_1 = cVar4;
      param_1 = param_1 + 1;
    }
    if ((param_6 & 0x20) != 0) {
      if (param_3 == 8) {
        *param_1 = '0';
        param_1 = param_1 + 1;
      }
      else if (param_3 == 0x10) {
        *param_1 = '0';
        param_1[1] = *(char *)(iVar6 + 0x21);
        param_1 = param_1 + 2;
      }
    }
    pcVar1 = param_1;
    if ((param_6 & 0x10) == 0) {
      while (0 < (int)(param_1 + (param_4 - (int)pcVar1))) {
        *pcVar1 = cVar5;
        pcVar1 = pcVar1 + 1;
      }
      iVar6 = 0;
      if (-1 < param_4) {
        iVar6 = param_4;
      }
      param_1 = param_1 + iVar6;
      param_4 = (param_4 + -1) - iVar6;
      pcVar1 = param_1;
    }
    for (; iVar2 < (int)(pcVar1 + (param_5 - (int)param_1)); param_1 = param_1 + 1) {
      *param_1 = '0';
    }
    pcVar1 = param_1;
    for (iVar6 = iVar2; 0 < iVar6; iVar6 = iVar6 + -1) {
      *pcVar1 = acStack_49[iVar6];
      pcVar1 = pcVar1 + 1;
    }
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    param_1 = param_1 + iVar2;
    pcVar1 = param_1;
    while (0 < (int)(param_1 + (param_4 - (int)pcVar1))) {
      *pcVar1 = ' ';
      pcVar1 = pcVar1 + 1;
    }
    if (param_4 < 0) {
      param_4 = 0;
    }
    param_1 = param_1 + param_4;
  }
  else {
    param_1 = (char *)0x0;
  }
  return param_1;
}


