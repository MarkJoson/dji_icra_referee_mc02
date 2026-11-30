/* 004338f0 scroll_text_refresh */

/* WARNING: Removing unreachable block (ram,0x0043394c) */

void scroll_text_refresh(char *param_1)

{
  byte bVar1;
  longlong lVar2;
  size_t sVar3;
  int iVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_38 (*( timeval * )( __frame + 0 ))
#define local_30 (*( short (*)[6] )( __frame + 8 ))

  sVar3 = strlen(param_1);
  bVar1 = param_1[0x82];
  if (param_1[0x8d] != '\0') {
    gettimeofday(&local_38,(__timezone_ptr_t)0x0);
    lVar2 = (longlong)local_38.tv_sec * 1000 + (longlong)(local_38.tv_usec / 1000);
    uVar7 = (uint)lVar2;
    if (((uint)((ulonglong)lVar2 >> 0x20) != (uint)(uVar7 < uVar7 - *(int_u *)(param_1 + 0x90))) ||
       (*(uint *)(param_1 + 0x84) <= uVar7 - *(int_u *)(param_1 + 0x90))) {
      iVar8 = ((sVar3 * 6 & 0xffff) - (uint)bVar1) * 0x10000;
      uVar9 = iVar8 >> 0x10;
      oled_clear_frame(param_1[0x80],param_1[0x81],param_1[0x80] + param_1[0x82],
                       param_1[0x81] + '\f',0);
      iVar11 = (int)(short)sVar3;
      if ((int)uVar9 < 1) {
        if (param_1[0x8c] == '\x02') {
          uVar9 = (uint)(short)((int)(uVar9 - (iVar8 >> 0x1f)) >> 1);
        }
        else {
          uVar9 = uVar9 & -(uint)(param_1[0x8c] == '\x01');
        }
        iVar8 = 0;
        while (iVar8 < iVar11) {
          uVar6 = (uint)(byte)param_1[iVar8];
          uVar7 = (uint)(byte)param_1[0x80];
          if (uVar6 - 0x20 < 0x5e) {
            oled_show_char_box(0,(uVar7 - uVar9) + iVar8 * 6 & 0xff,param_1[0x81],uVar7,
                               param_1[0x81],param_1[0x82],0xc,uVar6,0xc,0);
            iVar8 = iVar8 + 1;
          }
          else {
            buffer_ShowChinese1212_box
                      (0,(int)(((uVar7 - uVar9) + iVar8 * 6) * 0x1000000) >> 0x18,(int)param_1[0x81]
                       ,uVar7,param_1[0x81],param_1[0x82],0xc,0,param_1 + iVar8);
            iVar8 = iVar8 + 2;
          }
        }
      }
      else {
        iVar8 = *(int_u *)(param_1 + 0x88);
        uVar9 = (int)(short)(sVar3 * 6) + 6;
        if (uVar9 == 0) {
          trap(0x1c00);
        }
        *(uint *)(param_1 + 0x88) = iVar8 + 1U;
        *(uint *)(param_1 + 0x90) = uVar7;
        iVar10 = 0;
        local_30[0] = (short)((iVar8 + 1U) % uVar9);
        local_30[1] = local_30[0] - (short)uVar9;
        do {
          for (iVar8 = 0; iVar8 < iVar11; iVar8 = iVar8 + 1) {
            bVar1 = param_1[0x80];
            iVar12 = (int)*(short_u *)((int)local_30 + iVar10);
            iVar4 = ((char)bVar1 - iVar12) + iVar8 * 6;
            uVar7 = (uint)(byte)param_1[0x82];
            if ((int)(uVar7 + 0x18) < iVar4) break;
            pbVar5 = (byte *)(param_1 + iVar8);
            if (((char)bVar1 + -0x18 <= iVar4) || (0x5d < (byte)(*pbVar5 - 0x20))) {
              uVar9 = (uint)bVar1;
              if (*pbVar5 - 0x20 < 0x5e) {
                oled_show_char_box(0,(uVar9 - iVar12) + iVar8 * 6 & 0xff,param_1[0x81],uVar9,
                                   param_1[0x81],uVar7,0xc,(uint)*pbVar5,0xc,0);
              }
              else {
                iVar4 = iVar8 * 6;
                iVar8 = iVar8 + 1;
                buffer_ShowChinese1212_box
                          (0,(int)(((uVar9 - iVar12) + iVar4) * 0x1000000) >> 0x18,
                           (int)param_1[0x81],uVar9,param_1[0x81],uVar7,0xc,0,pbVar5);
              }
              if (iVar8 == iVar11 + -1) {
                oled_show_char_box(0,((uint)(byte)param_1[0x80] - iVar12) + iVar11 * 6 & 0xff,
                                   param_1[0x81],(uint)(byte)param_1[0x80],param_1[0x81],
                                   param_1[0x82],0xc,0x20,0xc,0);
              }
            }
          }
          iVar10 = iVar10 + 2;
        } while (iVar10 != 4);
      }
    }
  }
  return;
}


