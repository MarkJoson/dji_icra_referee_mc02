/* 8001d6e4 FUN_8001d6e4 */

undefined4 * FUN_8001d6e4(undefined4 *param_1,int param_2)

{
  undefined4 *puVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined4 uVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *puVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  
  iVar4 = DAT_8002abb4;
  if (param_2 < 0) {
LAB_8001d728:
    puVar1 = (undefined4 *)0x0;
  }
  else {
    puVar1 = param_1 + -2;
    if (param_1 == (undefined4 *)0x0) {
      puVar1 = (undefined4 *)FUN_8001cf14(param_2);
      return puVar1;
    }
    uVar9 = param_1[-1] & 0xfffffffc;
    uVar10 = 0x10;
    if (0x16 < (int)(param_2 + 0xbU)) {
      uVar10 = param_2 + 0xbU & 0xfffffff8;
    }
    uVar2 = uVar9 - uVar10;
    uVar11 = uVar9;
    if ((int)uVar9 < (int)uVar10) {
      iVar3 = (int)puVar1 + uVar9;
      iVar7 = *(int *)(DAT_8002abb4 + -0x5c98);
      if ((iVar3 == iVar7) ||
         ((*(uint *)(iVar3 + (*(uint *)(iVar3 + 4) & 0xfffffffe) + 4) & 1) == 0)) {
        uVar2 = *(uint *)(iVar3 + 4) & 0xfffffffc;
        uVar11 = uVar2 + uVar9;
        if (iVar3 == iVar7) {
          if ((int)(uVar10 + 0x10) <= (int)uVar11) {
            *(uint *)(DAT_8002abb4 + -0x5c98) = (int)puVar1 + uVar10;
            *(uint *)((int)puVar1 + uVar10 + 4) = uVar11 - uVar10 | 1;
            param_1[-1] = uVar10 | param_1[-1] & 1;
            return param_1;
          }
          goto LAB_8001d844;
        }
        if ((int)uVar11 < (int)uVar10) goto LAB_8001d844;
        iVar7 = *(int *)(iVar3 + 0xc);
        iVar4 = *(int *)(iVar3 + 8);
        *(int *)(iVar4 + 0xc) = iVar7;
        *(int *)(iVar7 + 8) = iVar4;
      }
      else {
        uVar2 = 0;
        iVar3 = 0;
LAB_8001d844:
        if ((param_1[-1] & 1) == 0) {
          puVar8 = (undefined4 *)((int)puVar1 - param_1[-2]);
          if (iVar3 == 0) {
LAB_8001da3c:
            uVar11 = (puVar8[1] & 0xfffffffc) + uVar9;
            if ((puVar8 == (undefined4 *)0x0) || ((int)uVar11 < (int)uVar10)) goto LAB_8001db1c;
            iVar4 = puVar8[3];
            iVar3 = puVar8[2];
            *(int *)(iVar3 + 0xc) = iVar4;
            *(int *)(iVar4 + 8) = iVar3;
            uVar9 = uVar9 - 4;
            puVar1 = puVar8 + 2;
            if (uVar9 < 0x25) {
              uVar5 = *param_1;
              if (0x13 < uVar9) {
                puVar8[2] = uVar5;
                puVar8[3] = param_1[1];
                if (uVar9 < 0x1c) {
                  puVar1 = puVar8 + 4;
                  param_1 = param_1 + 2;
                }
                else {
                  puVar8[4] = param_1[2];
                  puVar8[5] = param_1[3];
                  if (uVar9 == 0x24) {
                    puVar8[6] = param_1[4];
                    puVar1 = puVar8 + 8;
                    puVar8[7] = param_1[5];
                    param_1 = param_1 + 6;
                  }
                  else {
                    puVar1 = puVar8 + 6;
                    param_1 = param_1 + 4;
                  }
                }
                uVar5 = *param_1;
              }
              *puVar1 = uVar5;
              puVar1[1] = param_1[1];
              puVar1[2] = param_1[2];
            }
            else {
              FUN_80022634(puVar1,param_1);
            }
          }
          else {
            uVar11 = (puVar8[1] & 0xfffffffc) + uVar9 + uVar2;
            if (iVar3 == iVar7) {
              uVar2 = uVar9 - 4;
              if ((int)(uVar10 + 0x10) <= (int)uVar11) {
                iVar3 = puVar8[3];
                iVar7 = puVar8[2];
                *(int *)(iVar7 + 0xc) = iVar3;
                *(int *)(iVar3 + 8) = iVar7;
                puVar1 = puVar8 + 2;
                if (uVar2 < 0x25) {
                  puVar6 = puVar1;
                  if (0x13 < uVar2) {
                    puVar8[2] = *param_1;
                    puVar8[3] = param_1[1];
                    if (uVar2 < 0x1c) {
                      puVar6 = puVar8 + 4;
                      param_1 = param_1 + 2;
                    }
                    else {
                      puVar8[4] = param_1[2];
                      puVar8[5] = param_1[3];
                      if (uVar2 == 0x24) {
                        puVar8[6] = param_1[4];
                        puVar6 = puVar8 + 8;
                        puVar8[7] = param_1[5];
                        param_1 = param_1 + 6;
                      }
                      else {
                        puVar6 = puVar8 + 6;
                        param_1 = param_1 + 4;
                      }
                    }
                  }
                  *puVar6 = *param_1;
                  puVar6[1] = param_1[1];
                  puVar6[2] = param_1[2];
                }
                else {
                  FUN_80022634(puVar1,param_1);
                }
                *(uint *)(iVar4 + -0x5c98) = (int)puVar8 + uVar10;
                *(uint *)((int)puVar8 + uVar10 + 4) = uVar11 - uVar10 | 1;
                puVar8[1] = uVar10 | puVar8[1] & 1;
                return puVar1;
              }
              goto LAB_8001da3c;
            }
            uVar2 = uVar9 - 4;
            if ((int)uVar11 < (int)uVar10) goto LAB_8001da3c;
            iVar7 = *(int *)(iVar3 + 0xc);
            iVar4 = *(int *)(iVar3 + 8);
            *(int *)(iVar4 + 0xc) = iVar7;
            *(int *)(iVar7 + 8) = iVar4;
            iVar4 = puVar8[3];
            iVar3 = puVar8[2];
            *(int *)(iVar3 + 0xc) = iVar4;
            *(int *)(iVar4 + 8) = iVar3;
            puVar1 = puVar8 + 2;
            if (uVar2 < 0x25) {
              uVar5 = *param_1;
              if (0x13 < uVar2) {
                puVar8[2] = uVar5;
                puVar8[3] = param_1[1];
                if (uVar2 < 0x1c) {
                  puVar1 = puVar8 + 4;
                  param_1 = param_1 + 2;
                }
                else {
                  puVar8[4] = param_1[2];
                  puVar8[5] = param_1[3];
                  if (uVar2 == 0x24) {
                    puVar8[6] = param_1[4];
                    puVar1 = puVar8 + 8;
                    puVar8[7] = param_1[5];
                    param_1 = param_1 + 6;
                  }
                  else {
                    puVar1 = puVar8 + 6;
                    param_1 = param_1 + 4;
                  }
                }
                uVar5 = *param_1;
              }
              *puVar1 = uVar5;
              puVar1[1] = param_1[1];
              puVar1[2] = param_1[2];
            }
            else {
              FUN_80022634(puVar1,param_1);
            }
          }
          puVar1 = puVar8;
        }
        else {
LAB_8001db1c:
          puVar8 = (undefined4 *)FUN_8001cf14(param_2);
          if (puVar8 == (undefined4 *)0x0) goto LAB_8001d728;
          uVar11 = uVar9 - 4;
          if (puVar8 + -2 != (undefined4 *)((int)puVar1 + (param_1[-1] & 0xfffffffe))) {
            if (uVar11 < 0x25) {
              if (uVar11 < 0x14) {
                puVar1 = puVar8;
                puVar6 = param_1;
              }
              else {
                *puVar8 = *param_1;
                puVar8[1] = param_1[1];
                if (uVar11 < 0x1c) {
                  puVar1 = puVar8 + 2;
                  puVar6 = param_1 + 2;
                }
                else {
                  puVar8[2] = param_1[2];
                  puVar8[3] = param_1[3];
                  if (uVar11 == 0x24) {
                    puVar8[4] = param_1[4];
                    puVar8[5] = param_1[5];
                    puVar1 = puVar8 + 6;
                    puVar6 = param_1 + 6;
                  }
                  else {
                    puVar1 = puVar8 + 4;
                    puVar6 = param_1 + 4;
                  }
                }
              }
              *puVar1 = *puVar6;
              puVar1[1] = puVar6[1];
              puVar1[2] = puVar6[2];
            }
            else {
              FUN_80022634(puVar8,param_1);
            }
            FUN_8001ccc4(param_1);
            return puVar8;
          }
          uVar11 = uVar9 + (puVar8[-1] & 0xfffffffc);
        }
      }
      uVar2 = uVar11 - uVar10;
    }
    if (uVar2 < 0x10) {
      puVar1[1] = uVar11 | puVar1[1] & 1;
      *(uint *)((int)puVar1 + uVar11 + 4) = *(uint *)((int)puVar1 + uVar11 + 4) | 1;
      puVar1 = puVar1 + 2;
    }
    else {
      puVar1[1] = uVar10 | puVar1[1] & 1;
      *(uint *)((int)puVar1 + uVar10 + 4) = uVar2 | 1;
      *(uint *)((int)puVar1 + uVar2 + uVar10 + 4) = *(uint *)((int)puVar1 + uVar2 + uVar10 + 4) | 1;
      FUN_8001ccc4((int)puVar1 + uVar10 + 8);
      puVar1 = puVar1 + 2;
    }
  }
  return puVar1;
}


