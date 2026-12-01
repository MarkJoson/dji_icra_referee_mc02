/* 80016478 FUN_80016478 */

bool FUN_80016478(undefined4 param_1,undefined4 param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  bool bVar6;
  undefined4 uVar7;
  undefined4 *puVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  
  bVar6 = true;
  if (2 < param_3) {
    iVar2 = FUN_80016220(*(undefined4 *)(param_4 + 4),DAT_8002abb4 + -0x72c8);
    iVar1 = DAT_8002abb4;
    if (iVar2 != 0) {
      param_3 = param_3 + -1;
      puVar8 = (undefined4 *)(param_4 + 4);
    }
    else {
      puVar8 = (undefined4 *)(param_4 + 8);
      param_3 = param_3 + -2;
    }
    iVar9 = -1;
    uVar10 = 0xffffffff;
    uVar4 = 0xffffffff;
    do {
      iVar3 = FUN_80016220(*puVar8,iVar1 + -0x72c4);
      uVar7 = *puVar8;
      if (iVar3 == 0) {
LAB_800165a8:
        iVar3 = FUN_80016220(uVar7,DAT_8002abb4 + -0x72c4);
        iVar9 = 0;
        if (iVar3 != 0) {
          iVar3 = FUN_80016220(*puVar8,DAT_8002abb4 + -0x72c0);
          iVar9 = 1;
          if (iVar3 != 0) goto LAB_800165ec;
        }
        iVar3 = 1;
        uVar11 = uVar4;
      }
      else {
        iVar3 = FUN_80016220(uVar7,DAT_8002abb4 + -0x72c0);
        uVar7 = *puVar8;
        if (iVar3 == 0) goto LAB_800165a8;
        iVar3 = FUN_80016220(uVar7,iVar1 + -0x72bc);
        if ((iVar3 == 0) || (iVar3 = FUN_80016220(*puVar8,DAT_8002abb4 + -0x72b8), iVar3 == 0)) {
          if (1 < param_3) {
            iVar3 = FUN_80016220(*puVar8,DAT_8002abb4 + -0x72bc);
            if (iVar3 == 0) {
              iVar3 = FUN_80022544(puVar8[1]);
              bVar6 = iVar3 == 0;
            }
            else {
              iVar3 = FUN_80016220(*puVar8,DAT_8002abb4 + -0x72b8);
              if (iVar3 != 0) goto LAB_800165ec;
              iVar3 = FUN_80022544(puVar8[1]);
              bVar6 = iVar3 != 0;
            }
            uVar11 = (uint)bVar6;
            if (iVar9 == 0) {
              uVar11 = (uint)(uVar11 != 0 || uVar10 != 0);
            }
            else {
              uVar4 = 0;
              if (uVar10 != 0) {
                uVar4 = uVar11;
              }
              if (iVar9 == 1) {
                uVar11 = uVar4;
              }
            }
            iVar3 = 2;
            goto LAB_800166cc;
          }
LAB_800165ec:
          uVar11 = 1;
          break;
        }
        if (param_3 < 3) goto LAB_800165ec;
        iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x6c30);
        if (iVar3 == 0) {
          iVar3 = FUN_80016220(*puVar8,puVar8[2]);
          uVar11 = (uint)(iVar3 == 0);
        }
        else {
          iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7ce0);
          if (iVar3 == 0) {
            iVar3 = FUN_80016220(*puVar8,puVar8[2]);
            uVar11 = (uint)(iVar3 != 0);
          }
          else {
            iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cd0);
            if (iVar3 == 0) {
              iVar3 = FUN_80016220(*puVar8,puVar8[2]);
              uVar11 = (uint)(0 < iVar3);
            }
            else {
              iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cc8);
              if (iVar3 == 0) {
                uVar11 = FUN_80016220(*puVar8,puVar8[2]);
                uVar11 = uVar11 >> 0x1f;
              }
              else {
                iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cd4);
                if (iVar3 == 0) {
                  iVar3 = FUN_80022d58(*puVar8,0,10);
                  iVar5 = FUN_80022d58(puVar8[2],0,10);
                  uVar11 = (uint)(iVar3 == iVar5);
                }
                else {
                  iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cdc);
                  if (iVar3 == 0) {
                    iVar3 = FUN_80022d58(*puVar8,0,10);
                    iVar5 = FUN_80022d58(puVar8[2],0,10);
                    uVar11 = (uint)(iVar3 != iVar5);
                  }
                  else {
                    iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cc4);
                    if (iVar3 == 0) {
                      iVar3 = FUN_80022d58(*puVar8,0,10);
                      iVar5 = FUN_80022d58(puVar8[2],0,10);
                      uVar11 = (uint)(iVar3 < iVar5);
                    }
                    else {
                      iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7cf0);
                      if (iVar3 == 0) {
                        iVar3 = FUN_80022d58(*puVar8,0,10);
                        iVar5 = FUN_80022d58(puVar8[2],0,10);
                        bVar6 = iVar5 < iVar3;
                      }
                      else {
                        iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7ccc);
                        if (iVar3 == 0) {
                          iVar3 = FUN_80022d58(*puVar8,0,10);
                          iVar5 = FUN_80022d58(puVar8[2],0,10);
                          uVar11 = (uint)(iVar5 < iVar3);
                          goto LAB_80016a38;
                        }
                        iVar3 = FUN_80016220(puVar8[1],DAT_8002abbc + 0x7ce8);
                        if (iVar3 != 0) goto LAB_800165ec;
                        iVar3 = FUN_80022d58(*puVar8,0,10);
                        iVar5 = FUN_80022d58(puVar8[2],0,10);
                        bVar6 = iVar3 < iVar5;
                      }
                      uVar11 = bVar6 ^ 1;
                    }
                  }
                }
              }
            }
          }
        }
LAB_80016a38:
        if (iVar9 == 0) {
          uVar11 = (uint)(uVar11 != 0 || uVar10 != 0);
          iVar3 = 3;
LAB_800166cc:
          iVar9 = -1;
          uVar4 = uVar10;
        }
        else {
          iVar3 = 3;
          if (iVar9 != 1) goto LAB_800166cc;
          iVar9 = -1;
          uVar4 = uVar10;
          if (uVar10 == 0) {
            uVar11 = 0;
          }
        }
      }
      param_3 = param_3 - iVar3;
      puVar8 = puVar8 + iVar3;
      uVar10 = uVar4;
      uVar4 = uVar11;
    } while (0 < param_3);
    if (iVar2 == 0) {
      uVar11 = (uint)(uVar11 == 0);
    }
    bVar6 = uVar11 == 0;
  }
  return bVar6;
}


