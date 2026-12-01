/* 80023364 FUN_80023364 */

undefined4
FUN_80023364(uint *param_1,byte *param_2,int param_3,undefined4 *param_4,int param_5,uint param_6,
            uint *param_7)

{
  byte bVar1;
  ushort uVar2;
  bool bVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  byte *pbVar7;
  byte *pbVar8;
  uint uVar9;
  byte *pbVar10;
  uint uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  uint uVar22;
  int iVar23;
  int iVar24;
  int iVar25;
  ushort *puVar26;
  int iVar27;
  ushort *puVar28;
  int iVar29;
  
  uVar13 = param_1[3];
  uVar5 = param_1[2];
  uVar6 = param_1[1];
  uVar22 = *param_1;
  *param_4 = 0;
  *param_7 = 0;
  uVar9 = param_1[1];
  for (uVar4 = 0; uVar4 < (0x300 << (uVar22 + uVar9 & 0x1f)) + 0x736U; uVar4 = uVar4 + 1) {
    *(undefined2 *)(uVar13 + uVar4 * 2) = 0x400;
  }
  pbVar10 = param_2 + param_3;
  uVar4 = 0;
  pbVar7 = param_2;
  do {
    if (pbVar7 == pbVar10) {
      return 1;
    }
    pbVar8 = pbVar7 + 1;
    uVar4 = (uint)*pbVar7 | uVar4 << 8;
    pbVar7 = pbVar8;
  } while (pbVar8 != param_2 + 5);
  uVar9 = 0xffffffff;
  uVar21 = 1;
  uVar14 = 1;
  uVar11 = 0;
  uVar17 = 0;
  uVar12 = 0;
  uVar16 = 1;
  uVar15 = 1;
  while (uVar18 = uVar15, uVar12 < param_6) {
    uVar19 = uVar12 & (1 << (uVar5 & 0x1f)) - 1U;
    iVar23 = (uVar11 * 0x10 + uVar19) * 2;
    puVar26 = (ushort *)(uVar13 + iVar23);
    if (uVar9 < 0x1000000) {
      if (pbVar8 == pbVar10) {
        return 1;
      }
      uVar9 = uVar9 << 8;
      uVar4 = (uint)*pbVar8 | uVar4 << 8;
      pbVar8 = pbVar8 + 1;
    }
    uVar2 = *puVar26;
    uVar20 = (uVar9 >> 0xb) * (uint)uVar2;
    uVar9 = uVar9 - uVar20;
    uVar15 = uVar18;
    if (uVar4 < uVar20) {
      *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
      iVar23 = (((int)uVar17 >> (8 - uVar22 & 0x1f)) +
               ((uVar12 & (1 << (uVar6 & 0x1f)) - 1U) << (uVar22 & 0x1f))) * 0x600 + uVar13 + 0xe6c;
      uVar18 = 1;
      uVar9 = uVar20;
      if (6 < (int)uVar11) {
        uVar17 = (uint)*(byte *)(param_5 + (uVar12 - uVar14));
        uVar18 = 1;
        do {
          uVar17 = uVar17 << 1;
          uVar19 = uVar17 & 0x100;
          puVar26 = (ushort *)(iVar23 + (uVar19 + 0x100 + uVar18) * 2);
          if (uVar20 < 0x1000000) {
            uVar20 = uVar20 << 8;
            if (pbVar8 == pbVar10) {
              return 1;
            }
            uVar4 = (uint)*pbVar8 | uVar4 << 8;
            pbVar8 = pbVar8 + 1;
          }
          uVar2 = *puVar26;
          uVar9 = (uVar20 >> 0xb) * (uint)uVar2;
          uVar18 = uVar18 * 2;
          if (uVar4 < uVar9) {
            *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
            uVar20 = uVar9;
            if (uVar19 != 0) break;
          }
          else {
            uVar20 = uVar20 - uVar9;
            uVar4 = uVar4 - uVar9;
            *puVar26 = uVar2 - (uVar2 >> 5);
            uVar18 = uVar18 + 1;
            uVar9 = uVar20;
            if (uVar19 == 0) break;
          }
          uVar9 = uVar20;
        } while ((int)uVar18 < 0x100);
      }
      while ((int)uVar18 < 0x100) {
        uVar18 = uVar18 * 2;
        puVar26 = (ushort *)(iVar23 + uVar18);
        if (uVar9 < 0x1000000) {
          if (pbVar8 == pbVar10) {
            return 1;
          }
          uVar9 = uVar9 << 8;
          uVar4 = (uint)*pbVar8 | uVar4 << 8;
          pbVar8 = pbVar8 + 1;
        }
        uVar2 = *puVar26;
        uVar17 = (uVar9 >> 0xb) * (uint)uVar2;
        if (uVar4 < uVar17) {
          *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
          uVar9 = uVar17;
        }
        else {
          uVar4 = uVar4 - uVar17;
          *puVar26 = uVar2 - (uVar2 >> 5);
          uVar18 = uVar18 + 1;
          uVar9 = uVar9 - uVar17;
        }
      }
      uVar17 = uVar18 & 0xff;
      uVar19 = uVar12 + 1;
      *(char *)(param_5 + uVar12) = (char)uVar18;
      uVar12 = uVar19;
      if ((int)uVar11 < 4) {
        uVar11 = 0;
      }
      else {
        bVar3 = (int)uVar11 < 10;
        uVar18 = uVar11 - 3;
        uVar11 = uVar11 - 6;
        if (bVar3) {
          uVar11 = uVar18;
        }
      }
LAB_80023cd8:
    }
    else {
      uVar4 = uVar4 - uVar20;
      *puVar26 = uVar2 - (uVar2 >> 5);
      iVar24 = (uVar11 + 0xc0) * 2;
      puVar26 = (ushort *)(uVar13 + iVar24);
      if (uVar9 < 0x1000000) {
        if (pbVar8 == pbVar10) {
          return 1;
        }
        uVar9 = uVar9 * 0x100;
        uVar4 = uVar4 * 0x100 | (uint)*pbVar8;
        pbVar8 = pbVar8 + 1;
      }
      uVar2 = *puVar26;
      uVar17 = (uVar9 >> 0xb) * (uint)uVar2;
      uVar9 = uVar9 - uVar17;
      uVar15 = uVar14;
      if (uVar4 < uVar17) {
        *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
        bVar3 = (int)uVar11 < 7;
        uVar11 = 3;
        if (bVar3) {
          uVar11 = 0;
        }
        puVar26 = (ushort *)(uVar13 + 0x664);
        uVar21 = uVar16;
      }
      else {
        uVar4 = uVar4 - uVar17;
        *puVar26 = uVar2 - (uVar2 >> 5);
        puVar26 = (ushort *)(uVar13 + iVar24 + 0x18);
        if (uVar9 < 0x1000000) {
          if (pbVar8 == pbVar10) {
            return 1;
          }
          uVar9 = uVar9 * 0x100;
          uVar4 = uVar4 * 0x100 | (uint)*pbVar8;
          pbVar8 = pbVar8 + 1;
        }
        uVar2 = *puVar26;
        uVar17 = (uVar9 >> 0xb) * (uint)uVar2;
        uVar9 = uVar9 - uVar17;
        if (uVar4 < uVar17) {
          *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
          puVar26 = (ushort *)(uVar13 + iVar23 + 0x1e0);
          if (uVar17 < 0x1000000) {
            uVar17 = uVar17 * 0x100;
            if (pbVar8 == pbVar10) {
              return 1;
            }
            uVar4 = (uint)*pbVar8 | uVar4 << 8;
            pbVar8 = pbVar8 + 1;
          }
          uVar2 = *puVar26;
          uVar9 = (uVar17 >> 0xb) * (uint)uVar2;
          uVar17 = uVar17 - uVar9;
          if (uVar4 < uVar9) {
            *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
            if (uVar12 == 0) {
              return 1;
            }
            uVar15 = 9;
            if (6 < (int)uVar11) {
              uVar15 = 0xb;
            }
            bVar1 = *(byte *)(param_5 + (uVar12 - uVar14));
            uVar17 = (uint)bVar1;
            *(byte *)(param_5 + uVar12) = bVar1;
            uVar11 = uVar15;
            uVar15 = uVar18;
            uVar12 = uVar12 + 1;
            goto LAB_80023cd8;
          }
          uVar4 = uVar4 - uVar9;
          *puVar26 = uVar2 - (uVar2 >> 5);
          uVar15 = uVar18;
          uVar18 = uVar14;
LAB_80023870:
          uVar14 = uVar18;
          uVar18 = uVar16;
        }
        else {
          uVar4 = uVar4 - uVar17;
          *puVar26 = uVar2 - (uVar2 >> 5);
          puVar26 = (ushort *)(uVar13 + iVar24 + 0x30);
          if (uVar9 < 0x1000000) {
            if (pbVar8 == pbVar10) {
              return 1;
            }
            uVar9 = uVar9 * 0x100;
            uVar4 = uVar4 * 0x100 | (uint)*pbVar8;
            pbVar8 = pbVar8 + 1;
          }
          uVar2 = *puVar26;
          uVar17 = (uVar9 >> 0xb) * (uint)uVar2;
          uVar9 = uVar9 - uVar17;
          if (uVar4 < uVar17) {
            *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
            goto LAB_80023870;
          }
          uVar4 = uVar4 - uVar17;
          *puVar26 = uVar2 - (uVar2 >> 5);
          puVar26 = (ushort *)(uVar13 + iVar24 + 0x48);
          if (uVar9 < 0x1000000) {
            if (pbVar8 == pbVar10) {
              return 1;
            }
            uVar9 = uVar9 * 0x100;
            uVar4 = uVar4 * 0x100 | (uint)*pbVar8;
            pbVar8 = pbVar8 + 1;
          }
          uVar2 = *puVar26;
          uVar17 = (uVar9 >> 0xb) * (uint)uVar2;
          if (uVar4 < uVar17) {
            *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
            uVar14 = uVar16;
          }
          else {
            uVar4 = uVar4 - uVar17;
            *puVar26 = uVar2 - (uVar2 >> 5);
            uVar17 = uVar9 - uVar17;
            uVar14 = uVar21;
            uVar21 = uVar16;
          }
        }
        bVar3 = 6 < (int)uVar11;
        uVar11 = 8;
        if (bVar3) {
          uVar11 = 0xb;
        }
        puVar26 = (ushort *)(uVar13 + 0xa68);
      }
      uVar9 = uVar17 >> 0xb;
      uVar16 = uVar17;
      if (uVar17 < 0x1000000) {
        uVar16 = uVar17 << 8;
        if (pbVar8 == pbVar10) {
          return 1;
        }
        uVar4 = (uint)*pbVar8 | uVar4 << 8;
        pbVar8 = pbVar8 + 1;
        uVar9 = (uVar17 & 0xffffff) >> 3;
      }
      uVar2 = *puVar26;
      uVar9 = uVar9 * uVar2;
      uVar16 = uVar16 - uVar9;
      if (uVar4 < uVar9) {
        *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
        iVar23 = uVar19 * 0x10 + 4;
        iVar24 = 0;
LAB_800239ec:
        puVar26 = (ushort *)((int)puVar26 + iVar23);
        iVar23 = 3;
      }
      else {
        uVar4 = uVar4 - uVar9;
        *puVar26 = uVar2 - (uVar2 >> 5);
        if (uVar16 < 0x1000000) {
          uVar16 = uVar16 * 0x100;
          if (pbVar8 == pbVar10) {
            return 1;
          }
          uVar4 = uVar4 * 0x100 | (uint)*pbVar8;
          pbVar8 = pbVar8 + 1;
        }
        uVar2 = puVar26[1];
        uVar9 = (uVar16 >> 0xb) * (uint)uVar2;
        if (uVar4 < uVar9) {
          puVar26[1] = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
          iVar23 = uVar19 * 0x10 + 0x104;
          iVar24 = 8;
          goto LAB_800239ec;
        }
        uVar4 = uVar4 - uVar9;
        puVar26[1] = uVar2 - (uVar2 >> 5);
        puVar26 = puVar26 + 0x102;
        uVar9 = uVar16 - uVar9;
        iVar24 = 0x10;
        iVar23 = 8;
      }
      iVar29 = 1;
      iVar27 = 2;
      iVar25 = iVar23;
      do {
        puVar28 = (ushort *)((int)puVar26 + iVar27);
        uVar16 = uVar9;
        if (uVar9 < 0x1000000) {
          if (pbVar8 == pbVar10) {
            return 1;
          }
          uVar16 = uVar9 << 8;
          uVar4 = (uint)*pbVar8 | uVar4 << 8;
          pbVar8 = pbVar8 + 1;
        }
        uVar2 = *puVar28;
        uVar9 = (uVar16 >> 0xb) * (uint)uVar2;
        if (uVar4 < uVar9) {
          *puVar28 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
          iVar29 = iVar29 << 1;
        }
        else {
          uVar4 = uVar4 - uVar9;
          *puVar28 = uVar2 - (uVar2 >> 5);
          iVar29 = iVar29 * 2 + 1;
          uVar9 = uVar16 - uVar9;
        }
        iVar25 = iVar25 + -1;
        iVar27 = iVar29 << 1;
      } while (iVar25 != 0);
      iVar24 = (iVar29 - (1 << iVar23)) + iVar24;
      if (uVar11 < 4) {
        iVar23 = 3;
        if (iVar24 < 4) {
          iVar23 = iVar24;
        }
        iVar25 = 6;
        iVar27 = 2;
        while( true ) {
          puVar26 = (ushort *)(uVar13 + iVar23 * 0x80 + 0x360 + iVar27);
          uVar14 = uVar9;
          if (uVar9 < 0x1000000) {
            if (pbVar8 == pbVar10) {
              return 1;
            }
            uVar14 = uVar9 << 8;
            uVar4 = (uint)*pbVar8 | uVar4 << 8;
            pbVar8 = pbVar8 + 1;
          }
          uVar2 = *puVar26;
          uVar9 = (uVar14 >> 0xb) * (uint)uVar2;
          if (uVar4 < uVar9) {
            *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
          }
          else {
            uVar4 = uVar4 - uVar9;
            *puVar26 = uVar2 - (uVar2 >> 5);
            iVar27 = iVar27 + 1;
            uVar9 = uVar14 - uVar9;
          }
          iVar25 = iVar25 + -1;
          if (iVar25 == 0) break;
          iVar27 = iVar27 << 1;
        }
        uVar16 = iVar27 - 0x40;
        if ((int)uVar16 < 4) {
          uVar14 = iVar27 - 0x3f;
        }
        else {
          uVar14 = uVar16 & 1 | 2;
          if ((int)uVar16 < 0xe) {
            uVar17 = ((int)uVar16 >> 1) - 1;
            uVar14 = uVar14 << (uVar17 & 0x1f);
            iVar23 = uVar13 + ((0x2af - uVar16) + uVar14) * 2;
          }
          else {
            iVar23 = ((int)uVar16 >> 1) + -5;
            do {
              if (uVar9 < 0x1000000) {
                if (pbVar8 == pbVar10) {
                  return 1;
                }
                uVar4 = (uint)*pbVar8 | uVar4 << 8;
                pbVar8 = pbVar8 + 1;
                uVar9 = (uVar9 & 0xffffff) << 7;
              }
              else {
                uVar9 = uVar9 >> 1;
              }
              uVar14 = uVar14 << 1;
              if (uVar9 <= uVar4) {
                uVar4 = uVar4 - uVar9;
                uVar14 = uVar14 | 1;
              }
              iVar23 = iVar23 + -1;
            } while (iVar23 != 0);
            iVar23 = uVar13 + 0x644;
            uVar14 = uVar14 << 4;
            uVar17 = 4;
          }
          iVar25 = 1;
          uVar16 = 1;
          do {
            puVar26 = (ushort *)(iVar23 + iVar25 * 2);
            uVar19 = uVar9;
            if (uVar9 < 0x1000000) {
              if (pbVar8 == pbVar10) {
                return 1;
              }
              uVar19 = uVar9 << 8;
              uVar4 = (uint)*pbVar8 | uVar4 << 8;
              pbVar8 = pbVar8 + 1;
            }
            uVar2 = *puVar26;
            uVar9 = (uVar19 >> 0xb) * (uint)uVar2;
            if (uVar4 < uVar9) {
              *puVar26 = uVar2 + (short)((int)(0x800 - (uint)uVar2) >> 5);
              iVar25 = iVar25 << 1;
            }
            else {
              uVar4 = uVar4 - uVar9;
              *puVar26 = uVar2 - (uVar2 >> 5);
              iVar25 = iVar25 * 2 + 1;
              uVar14 = uVar14 | uVar16;
              uVar9 = uVar19 - uVar9;
            }
            uVar17 = uVar17 - 1;
            uVar16 = uVar16 << 1;
          } while (uVar17 != 0);
          uVar14 = uVar14 + 1;
        }
        uVar11 = uVar11 + 7;
        if (uVar14 == 0) break;
      }
      iVar24 = iVar24 + 2;
      if (uVar12 < uVar14) {
        return 1;
      }
      do {
        bVar1 = *(byte *)((param_5 - uVar14) + uVar12);
        uVar17 = (uint)bVar1;
        iVar24 = iVar24 + -1;
        uVar12 = uVar12 + 1;
        *(byte *)(param_5 + uVar12 + -1) = bVar1;
        uVar16 = uVar18;
        if (iVar24 == 0) goto LAB_80023cd8;
      } while (uVar12 < param_6);
    }
  }
  if (uVar9 < 0x1000000) {
    if (pbVar8 == pbVar10) {
      return 1;
    }
    iVar23 = 1 - (int)param_2;
  }
  else {
    iVar23 = -(int)param_2;
  }
  *param_4 = pbVar8 + iVar23;
  *param_7 = uVar12;
  return 0;
}


