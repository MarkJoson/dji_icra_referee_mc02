/* 00432274 oled_show_char_box */

void oled_show_char_box(undefined1 param_1,uint param_2,uint param_3,uint param_4,byte param_5,
                       byte param_6,byte param_7,byte param_8,byte param_9,char param_10)

{
  undefined1 *puVar1;
  uint uVar2;
  uint uVar3;
  char cVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  uint uVar9;
  
  uVar5 = (uint)param_9;
  param_3 = param_3 & 0xff;
  uVar2 = param_8 - 0x20 & 0xff;
  param_2 = param_2 & 0xff;
  iVar8 = 0;
  uVar9 = param_3;
  do {
    if ((int)(((uint)(param_9 >> 3) + (uint)((param_9 & 7) != 0)) * (uint)(param_9 >> 1) * 0x1000000
             ) >> 0x18 <= (int)(short)iVar8) {
      return;
    }
    if (uVar5 == 0xc) {
      puVar1 = asc2_1206 + uVar2 * 0xc;
    }
    else {
      if (uVar5 != 0x10) {
        return;
      }
      puVar1 = asc2_1608 + uVar2 * 0x10;
    }
    uVar7 = (uint)(byte)puVar1[iVar8];
    uVar6 = 0;
    do {
      uVar3 = (uVar6 & 0xff) + uVar9 & 0xff;
      if ((((param_2 <= (param_4 & 0xff) + (uint)param_6) &&
           (uVar3 <= (uint)param_5 + (uint)param_7)) && ((param_4 & 0xff) <= param_2)) &&
         (((param_5 <= uVar3 && (-1 < (char)param_2)) && (uVar3 < 0x40)))) {
        cVar4 = param_10;
        if ((uVar7 & 0x80) != 0) {
          cVar4 = param_10 == '\0';
        }
        oled_draw_point(param_1,param_2,uVar3,cVar4);
      }
      uVar3 = (uVar9 + 1 & 0xff) + (uVar6 & 0xff) & 0xff;
      uVar7 = (int)(uVar7 << 0x11) >> 0x10;
      if (uVar3 - param_3 == uVar5) {
        param_2 = param_2 + 1 & 0xff;
        uVar3 = param_3;
        break;
      }
      uVar6 = (int)((uVar6 + 1) * 0x10000) >> 0x10;
    } while (uVar6 != 8);
    iVar8 = iVar8 + 1;
    uVar9 = uVar3;
  } while( true );
}


