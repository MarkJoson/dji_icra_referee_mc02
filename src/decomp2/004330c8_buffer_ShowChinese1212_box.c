/* 004330c8 buffer_ShowChinese1212_box */

void buffer_ShowChinese1212_box
               (undefined1 param_1,char param_2,byte param_3,uint param_4,byte param_5,byte param_6,
               byte param_7,char param_8,byte *param_9)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  char cVar4;
  uint uVar5;
  char cVar6;
  uint uVar7;
  int iVar8;
  int iVar9;
  
  iVar9 = (int)param_2;
  uVar1 = ((*param_9 + 0x50 & 0xff) * 0x5e + (param_9[1] - 0xa1)) * 0x18;
  if ((uVar1 < 0x40001) && (uVar1 <= CHINESE1212_LIB_SIZE - 0x18U)) {
    iVar8 = 0;
    uVar2 = (int)(char)param_3;
    do {
      uVar7 = uVar2 & 0xff;
      cVar6 = (&chinese1212)[iVar8 + uVar1];
      uVar5 = 0;
      do {
        uVar2 = (uVar5 & 0xff) + uVar7;
        iVar3 = (int)(char)uVar2;
        if ((((iVar9 <= (int)((param_4 & 0xff) + (uint)param_6)) &&
             (iVar3 <= (int)((uint)param_5 + (uint)param_7))) && ((int)(param_4 & 0xff) <= iVar9))
           && ((((int)(uint)param_5 <= iVar3 && (-1 < iVar9)) && ((uVar2 & 0xff) < 0x40)))) {
          cVar4 = param_8;
          if (cVar6 < '\0') {
            cVar4 = param_8 == '\0';
          }
          oled_draw_point(param_1,iVar9,iVar3,cVar4);
        }
        uVar2 = (int)(((uVar5 & 0xff) + uVar7 + 1) * 0x1000000) >> 0x18;
        cVar6 = cVar6 << 1;
        if (uVar2 - param_3 == 0xc) {
          iVar9 = (iVar9 + 1) * 0x1000000 >> 0x18;
          uVar2 = (int)(char)param_3;
          break;
        }
        uVar5 = uVar5 + 1;
      } while (uVar5 != 8);
      iVar8 = iVar8 + 1;
    } while (iVar8 != 0x18);
  }
  return;
}


