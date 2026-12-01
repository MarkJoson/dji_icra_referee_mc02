/* 80018d38 FUN_80018d38 */

int FUN_80018d38(int *param_1)

{
  int iVar1;
  char *pcVar2;
  int iVar3;
  char *pcVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  
  iVar6 = DAT_8002abb4;
  pcVar2 = (char *)*param_1;
  if ((pcVar2 == (char *)0x0) || (*pcVar2 == '\0')) {
    iVar8 = DAT_8002abb4 + -0x6e44;
    iVar7 = DAT_8002abb4 + -0x6e50;
    while ((*param_1 == 0 || (iVar3 = FUN_80022544(), iVar3 == 0))) {
      param_1[1] = 1;
      iVar3 = iVar7;
      if (param_1[2] != 1) {
        iVar3 = iVar8;
      }
      iVar3 = FUN_8001bf04(iVar3);
      pcVar2 = DAT_8002ac40;
      if (iVar3 == -1) {
        *(undefined4 *)(iVar6 + -0x4908) = 0;
        param_1[1] = 0;
      }
      iVar3 = FUN_80022544(pcVar2);
      pcVar2 = DAT_8002ac40;
      pcVar4 = DAT_8002ac40 + iVar3;
      *pcVar4 = '\n';
      pcVar4[1] = '\0';
      iVar3 = FUN_800174e0();
      if (iVar3 != 0) {
        *(undefined4 *)(iVar6 + -0x4908) = 0;
      }
      FUN_800174f8();
      iVar3 = DAT_8002abb4;
      *(undefined4 *)(DAT_8002abb4 + -0x490c) = 0;
      iVar1 = DAT_8002abb4;
      if (param_1[2] == 1) {
        if (*pcVar2 == '\n') {
          if (*(int *)(iVar6 + -0x4908) == 0) {
            FUN_80018630(DAT_8002abb4 + -0x4d50,DAT_8002ac40);
          }
          else {
            *(undefined4 *)(iVar3 + -0x490c) = 1;
          }
        }
        else {
          FUN_80018630(DAT_8002abb4 + -0x4d50,DAT_8002ac40);
          *(undefined4 *)(iVar6 + -0x4908) = 1;
        }
        *param_1 = iVar1 + -0x4d50;
      }
      else {
        if (*pcVar2 == '\n') {
LAB_80018f4c:
          iVar3 = param_1[1];
        }
        else {
          iVar3 = FUN_80022544(DAT_8002abb4 + -0x4d50);
          iVar5 = FUN_80022544(DAT_8002ac40);
          if (0x3ff < (uint)(iVar5 + iVar3)) {
            *(undefined1 *)(iVar1 + -0x4d50) = 10;
            *(undefined1 *)(iVar1 + -0x4d4f) = 0;
            *(undefined4 *)(iVar6 + -0x4908) = 0;
            goto LAB_80018f4c;
          }
          iVar3 = FUN_80022544(iVar1 + -0x4d50);
          iVar3 = iVar1 + -0x4d50 + iVar3;
          *(undefined1 *)(iVar3 + -1) = 0x20;
          FUN_80018630(iVar3,DAT_8002ac40);
          iVar3 = param_1[1];
        }
        iVar1 = DAT_8002abb4;
        if (iVar3 == 0) {
          *(undefined1 *)(DAT_8002abb4 + -0x4d50) = 10;
          *(undefined1 *)(iVar1 + -0x4d4f) = 0;
          *param_1 = (int)pcVar2;
        }
        else {
          *param_1 = (int)pcVar2;
        }
      }
    }
    param_1[2] = 2;
    pcVar2 = (char *)*param_1;
    iVar6 = 0;
    if ((pcVar2 != (char *)0x0) && (*pcVar2 != '\0')) {
      *param_1 = (int)(pcVar2 + 1);
      iVar6 = (int)*pcVar2;
    }
  }
  else {
    *param_1 = (int)(pcVar2 + 1);
    iVar6 = (int)*pcVar2;
  }
  return iVar6;
}


