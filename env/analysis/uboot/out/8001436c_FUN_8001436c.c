/* 8001436c FUN_8001436c */

void FUN_8001436c(char param_1)

{
  int iVar1;
  uint *puVar2;
  undefined1 *puVar3;
  char *pcVar4;
  undefined1 *puVar5;
  int *piVar6;
  int iVar7;
  undefined1 uVar8;
  char cVar9;
  int iVar10;
  int iVar11;
  char *pcVar12;
  
  pcVar4 = DAT_8002acc0;
  *DAT_8002acc0 = '\r';
  puVar2 = DAT_8002acb0;
  *DAT_8002acb0 = 0;
  puVar3 = DAT_8002acb4;
  *DAT_8002acb4 = 0;
  puVar5 = DAT_8002acd4;
  *DAT_8002acd4 = 0x23;
  iVar11 = DAT_8002acdc;
  piVar6 = DAT_8002acd8;
  if (*DAT_8002acd8 == DAT_8002acdc + 0x13) {
    *DAT_8002acd8 = DAT_8002acdc + 0x12;
  }
  iVar7 = DAT_8002acdc;
  iVar1 = DAT_8002abb4;
  iVar11 = *piVar6 - iVar11;
  iVar10 = DAT_8002abb4 + -0x4d90;
  if (iVar11 < 1) {
    iVar11 = 3;
  }
  else {
    *(undefined1 *)(DAT_8002abb4 + -0x4d8c) = 0x7e;
    if (iVar11 + -1 < 1) {
      iVar11 = 4;
    }
    else {
      *(undefined1 *)(iVar1 + -0x4d8b) = 0x21;
      if (iVar11 + -2 < 1) {
        iVar11 = 5;
      }
      else {
        *puVar2 = (int)*(char *)(iVar7 + 2) - 0x20U & 0xff;
        *(undefined1 *)(iVar1 + -0x4d8a) = 0x20;
        if (iVar11 + -3 < 1) {
          iVar11 = 6;
        }
        else {
          uVar8 = FUN_80014020((int)*(char *)(iVar7 + 3));
          *puVar3 = uVar8;
          *(undefined1 *)(iVar1 + -0x4d89) = 0x40;
          if (iVar11 + -4 < 1) {
            iVar11 = 7;
          }
          else {
            *pcVar4 = *(char *)(iVar7 + 4) + -0x20;
            *(undefined1 *)(iVar1 + -0x4d88) = 0x2d;
            if (iVar11 + -5 < 1) {
              iVar11 = 8;
            }
            else {
              *puVar5 = *(undefined1 *)(iVar7 + 5);
              *(undefined1 *)(iVar1 + -0x4d87) = 0x23;
              if (iVar11 + -6 < 1) {
                iVar11 = 9;
              }
              else {
                *(undefined1 *)(iVar1 + -0x4d86) = 0x4e;
                if (iVar11 + -7 < 1) {
                  iVar11 = 10;
                }
                else {
                  *(undefined1 *)(iVar1 + -0x4d85) = 0x31;
                  if (iVar11 + -8 < 1) {
                    iVar11 = 0xb;
                  }
                  else {
                    *(undefined1 *)(iVar1 + -0x4d84) = 0x4e;
                    if (iVar11 + -9 < 1) {
                      iVar11 = 0xc;
                    }
                    else {
                      *(undefined1 *)(iVar1 + -0x4d83) = 0x22;
                      *(undefined1 *)(iVar1 + -0x4d82) = 0x20;
                      *(undefined1 *)(iVar1 + -0x4d81) = 0x7e;
                      *(undefined1 *)(iVar1 + -0x4d80) = 0x7e;
                      iVar11 = 0x10;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  *(undefined1 *)(iVar1 + -0x4d90) = 1;
  *(char *)(iVar1 + -0x4d8f) = (char)iVar11 + ' ';
  *(char *)(iVar1 + -0x4d8e) = param_1 + ' ';
  *(undefined1 *)(iVar1 + -0x4d8d) = 0x59;
  pcVar12 = (char *)(iVar10 + iVar11 + 1);
  *pcVar12 = '\0';
  cVar9 = FUN_80014054(DAT_8002abb4 + -0x4d8f);
  *pcVar12 = cVar9 + ' ';
  *(char *)(iVar10 + iVar11 + 2) = *pcVar4;
  *(undefined1 *)(iVar10 + iVar11 + 3) = 0;
  FUN_8001407c(iVar10);
  return;
}


