/* 00433578 scroll_text */

/* WARNING: Removing unreachable block (ram,0x0043365c) */

void scroll_text(char *param_1,byte param_2,byte param_3,byte param_4,uint param_5,int param_6,
                char *param_7,undefined4 param_8)

{
  int iVar1;
  size_t sVar2;
  byte *pbVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  char acStack_b0 [128];
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_30 (*( timeval * )( __frame + 0 ))
  undefined1 *local_28;
  
  uVar6 = (uint)param_3;
  uVar9 = (uint)param_2;
  uVar8 = (uint)param_4;
  local_28 = (undefined1 *)&param_8;
  vsnprintf(acStack_b0,0x80,param_7,local_28);
  iVar1 = strncmp(acStack_b0,param_1,0x80);
  if ((((iVar1 != 0) || (param_1[0x8d] == '\0')) || ((byte)param_1[0x8c] != param_5)) ||
     ((((int)param_1[0x80] != uVar9 || ((int)param_1[0x81] != uVar6)) ||
      (((byte)param_1[0x82] != uVar8 || (*(int_u *)(param_1 + 0x84) != param_6)))))) {
    gettimeofday(&local_30,(__timezone_ptr_t)0x0);
    memset(param_1,0,0x94);
    *(int_u *)(param_1 + 0x90) = local_30.tv_usec / 1000 + local_30.tv_sec * 1000;
    *(int_u *)(param_1 + 0x84) = param_6;
    param_1[0x8d] = '\x01';
    param_1[0x80] = param_2;
    param_1[0x81] = param_3;
    param_1[0x82] = param_4;
    param_1[0x8c] = (char)param_5;
    strcpy(param_1,acStack_b0);
    sVar2 = strlen(param_1);
    iVar1 = ((sVar2 & 0xff) * 6 - (uint)(byte)param_1[0x82]) * 0x10000;
    uVar7 = iVar1 >> 0x10;
    if ((int)uVar7 < 0) {
      if (param_5 == 2) {
        uVar7 = (int)(uVar7 - (iVar1 >> 0x1f)) >> 1;
      }
      else {
        uVar7 = uVar7 & -(uint)(param_5 == 1);
      }
    }
    else {
      uVar7 = 0;
    }
    iVar1 = 0;
    oled_clear_frame(uVar9,uVar6,uVar9 + uVar8 & 0xff,uVar6 + 0xc & 0xff,0);
    do {
      pbVar3 = (byte *)(param_1 + iVar1);
      if ((int)(sVar2 & 0xff) <= iVar1) {
        return;
      }
      uVar9 = (uint)*pbVar3;
      uVar6 = (uint)(byte)param_1[0x80];
      if (uVar9 - 0x20 < 0x5e) {
        oled_show_char_box(0,(uVar6 - uVar7) + iVar1 * 6 & 0xff,param_1[0x81],uVar6,param_1[0x81],
                           param_1[0x82],0xc,uVar9,0xc,0);
        iVar4 = iVar1 << 1;
      }
      else {
        iVar4 = iVar1 * 6;
        iVar1 = iVar1 + 1;
        buffer_ShowChinese1212_box
                  (0,(int)(((uVar6 - uVar7) + iVar4) * 0x1000000) >> 0x18,(int)param_1[0x81],uVar6,
                   param_1[0x81],param_1[0x82],0xc,0,pbVar3);
        iVar4 = iVar1 * 2;
      }
      iVar5 = iVar1 * 8;
      iVar1 = iVar1 + 1;
    } while (iVar5 - iVar4 <= (int)(uVar8 + 0x18));
  }
  return;
}


