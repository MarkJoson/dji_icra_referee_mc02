/* 8001bda0 FUN_8001bda0 */

char * FUN_8001bda0(int param_1,uint *param_2,int *param_3,int param_4)

{
  char *pcVar1;
  int iVar2;
  
  if (*(char *)(param_1 + -1) == '\t') {
    iVar2 = DAT_8002abb4 + -0x5ef4;
    while (param_4 < (int)*param_2) {
      FUN_80017250(iVar2);
      *param_2 = *param_2 - 1;
    }
    iVar2 = DAT_8002abb4 + -0x5f00;
    for (pcVar1 = DAT_8002ac40; pcVar1 < (char *)(param_1 + -1); pcVar1 = pcVar1 + 1) {
      if (*pcVar1 == '\t') {
        FUN_80017250(iVar2 + (*param_2 & 7));
        *param_2 = *param_2 + (8 - (*param_2 & 7));
      }
      else {
        *param_2 = *param_2 + 1;
        FUN_80017204((int)*pcVar1);
      }
    }
    iVar2 = *param_3;
  }
  else {
    FUN_80017250(DAT_8002abb4 + -0x5ef4);
    *param_2 = *param_2 - 1;
    iVar2 = *param_3;
  }
  *param_3 = iVar2 + -1;
  return (char *)(param_1 + -1);
}


