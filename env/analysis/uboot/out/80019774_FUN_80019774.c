/* 80019774 FUN_80019774 */

bool FUN_80019774(undefined4 *param_1,undefined4 *param_2)

{
  char cVar1;
  char *pcVar2;
  bool bVar3;
  char *pcVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  
  piVar6 = (int *)*param_2;
  if ((param_1[1] != 0) || (bVar3 = false, param_1[4] != 0)) {
    if (piVar6[2] == 0) {
      if (*piVar6 == 0) {
        if ((param_2[6] & 2) == 0) {
          pcVar2 = (char *)*param_1;
        }
        else {
          iVar5 = FUN_80019528(param_1,param_2);
          if (iVar5 != 0) {
            return param_2[3] == 0xd;
          }
          pcVar2 = (char *)*param_1;
        }
      }
      else {
        pcVar2 = (char *)*param_1;
      }
      iVar5 = 1;
      for (; (pcVar2 != (char *)0x0 && (*pcVar2 != '\0')); pcVar2 = pcVar2 + (*pcVar2 == '\\') + 1)
      {
        iVar5 = iVar5 + 1;
      }
      pcVar2 = (char *)FUN_8001cf14(iVar5);
      if (pcVar2 == (char *)0x0) {
        bVar3 = true;
      }
      else {
        if (*piVar6 == 0) {
          piVar6[1] = 0;
        }
        iVar5 = piVar6[1];
        piVar6[1] = iVar5 + 1;
        iVar7 = (iVar5 + 2) * 4;
        iVar5 = FUN_8001d6e4(*piVar6,iVar7);
        *piVar6 = iVar5;
        if (iVar5 == 0) {
          bVar3 = true;
        }
        else {
          *(char **)(iVar5 + iVar7 + -8) = pcVar2;
          *(undefined4 *)(*piVar6 + iVar7 + -4) = 0;
          for (pcVar4 = (char *)*param_1;
              (pcVar4 != (char *)0x0 && (cVar1 = *pcVar4, cVar1 != '\0'));
              pcVar4 = pcVar4 + (cVar1 == '\\') + 1) {
            *pcVar2 = pcVar4[cVar1 == '\\'];
            pcVar2 = pcVar2 + 1;
          }
          *pcVar2 = '\0';
          FUN_80018680(param_1);
          if (param_2[3] == 6) {
            FUN_80019774(param_1,param_2);
            FUN_80019480(param_2,1);
            bVar3 = false;
          }
          else {
            bVar3 = false;
          }
        }
      }
    }
    else {
      FUN_80018730();
      bVar3 = true;
    }
  }
  return bVar3;
}


