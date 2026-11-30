/* 004320e8 oled_show_char */

void oled_show_char(undefined1 param_1,char param_2,uint param_3,int param_4,byte param_5,
                   char param_6)

{
  uint uVar1;
  undefined1 *puVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  uint uVar7;
  uint uVar8;
  
  uVar7 = (uint)param_5;
  uVar1 = param_4 - 0x20U & 0xff;
  param_3 = param_3 & 0xff;
  uVar4 = 0;
  uVar5 = param_3;
  do {
    if ((((uint)(param_5 >> 3) + (uint)((param_5 & 7) != 0)) * (uint)(param_5 >> 1) & 0xff) <=
        (uVar4 & 0xff)) {
      return;
    }
    if (uVar7 == 0xc) {
      puVar2 = asc2_1206 + uVar1 * 0xc;
    }
    else {
      if (uVar7 != 0x10) {
        return;
      }
      puVar2 = asc2_1608 + uVar1 * 0x10;
    }
    uVar8 = uVar5 + 8;
    cVar6 = puVar2[uVar4];
    do {
      cVar3 = param_6;
      if (cVar6 < '\0') {
        cVar3 = param_6 == '\0';
      }
      oled_draw_point(param_1,param_2,uVar5,cVar3);
      uVar5 = uVar5 + 1 & 0xff;
      cVar6 = cVar6 << 1;
      if (uVar5 - param_3 == uVar7) {
        param_2 = param_2 + '\x01';
        uVar5 = param_3;
        break;
      }
    } while (uVar5 != (uVar8 & 0xff));
    uVar4 = uVar4 + 1;
  } while( true );
}


