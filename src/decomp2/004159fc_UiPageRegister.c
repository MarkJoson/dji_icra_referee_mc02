/* 004159fc UiPageRegister */

/* WARNING: Type propagation algorithm not settling */

undefined4 UiPageRegister(char *param_1,char *param_2,char *param_3,int param_4)

{
  bool bVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  uint uVar5;
  uint uVar6;
  undefined4 local_f0 [52];
  
  pcVar4 = DAT_0048aec0;
  local_f0[0] = 0;
  UiPageDeInit();
  if (pcVar4 == (char *)0x0) {
    *(char **)param_1 = param_2;
    DAT_0048aec0 = param_1;
    DAT_0048aec4 = param_1;
  }
  else {
    pcVar2 = param_2;
    if (param_1 != (char *)0x0) {
      while (pcVar2 != (char *)0x0) {
        while( true ) {
          iVar3 = strcmp(*(char **)pcVar4,param_2);
          uVar5 = 0;
          if (iVar3 != 0) break;
          if (param_3 == (char *)0x0) {
            if (param_4 == 0) {
              *(char **)(pcVar4 + 0x94) = param_1;
              return 1;
            }
            *(char **)(pcVar4 + 0x114) = param_1;
            return 1;
          }
          uVar6 = (uint)(byte)pcVar4[5];
          bVar1 = uVar6 != 0;
          while (bVar1) {
            iVar3 = strcmp(*(char **)(pcVar4 + (uVar5 + 5) * 4),param_3);
            if (iVar3 == 0) {
              if (param_4 == 0) {
                iVar3 = uVar5 + 0x25;
              }
              else {
                iVar3 = uVar5 + 0x45;
              }
              *(char **)(pcVar4 + (iVar3 + 1) * 4) = param_1;
              return 1;
            }
            uVar5 = (int)((uVar5 + 1) * 0x1000000) >> 0x18;
            bVar1 = (int)uVar5 < (int)uVar6;
          }
          if (uVar5 == uVar6) {
            return 0;
          }
        }
        for (; (int)uVar5 <= (int)(uint)(byte)pcVar4[5];
            uVar5 = (int)((uVar5 + 1) * 0x1000000) >> 0x18) {
          if (*(int *)(pcVar4 + (uVar5 + 0x25) * 4) != 0) {
            FUN_00415120(local_f0);
          }
          if (*(int *)(pcVar4 + (uVar5 + 0x45) * 4) != 0) {
            FUN_00415120(local_f0);
          }
        }
        pcVar4 = (char *)FUN_00415164(local_f0);
        pcVar2 = pcVar4;
      }
    }
  }
  return 1;
}


