/* 00432f30 buffer_ShowChinese1212 */

void buffer_ShowChinese1212(undefined1 param_1,char param_2,byte param_3,char param_4,byte *param_5)

{
  uint uVar1;
  char cVar2;
  uint uVar3;
  int iVar4;
  char cVar5;
  int iVar6;
  int iVar7;
  
  iVar6 = (int)param_2;
  uVar1 = ((*param_5 + 0x50 & 0xff) * 0x5e + (param_5[1] - 0xa1)) * 0x18;
  if ((uVar1 < 0x40001) && (uVar1 <= CHINESE1212_LIB_SIZE - 0x18U)) {
    iVar4 = 0;
    uVar3 = (int)(char)param_3;
    do {
      iVar7 = uVar3 + 8;
      cVar5 = (&chinese1212)[iVar4 + uVar1];
      do {
        if (-1 < iVar6) {
          cVar2 = param_4;
          if (cVar5 < '\0') {
            cVar2 = param_4 == '\0';
          }
          oled_draw_point(param_1,iVar6,uVar3 & 0xff,cVar2);
        }
        uVar3 = (int)((uVar3 + 1) * 0x1000000) >> 0x18;
        cVar5 = cVar5 << 1;
        if (uVar3 - param_3 == 0xc) {
          iVar6 = (iVar6 + 1) * 0x1000000 >> 0x18;
          uVar3 = (int)(char)param_3;
          break;
        }
      } while (uVar3 != iVar7 * 0x1000000 >> 0x18);
      iVar4 = iVar4 + 1;
    } while (iVar4 != 0x18);
  }
  return;
}


