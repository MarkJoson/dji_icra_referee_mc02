/* 00432a50 oled_show_picture */

void oled_show_picture(char param_1,uint param_2,ushort *param_3,char param_4)

{
  ushort uVar1;
  ushort uVar2;
  char cVar3;
  int iVar4;
  char cVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  uVar1 = param_3[1];
  uVar2 = *param_3;
  param_2 = param_2 & 0xff;
  iVar4 = 0;
  uVar7 = param_2;
  do {
    if (iVar4 == ((uint)(uVar1 >> 3) + (uint)((uVar1 & 7) != 0)) * (uint)uVar2) {
      return;
    }
    cVar5 = *(char *)(*(int_u *)(param_3 + 2) + iVar4);
    uVar8 = 0;
    do {
      cVar3 = param_4;
      if (cVar5 < '\0') {
        cVar3 = param_4 == '\0';
      }
      oled_draw_point(0,param_1,(uVar8 & 0xff) + uVar7 & 0xff,cVar3);
      uVar6 = (uVar7 + 1 & 0xff) + (uVar8 & 0xff) & 0xff;
      cVar5 = cVar5 << 1;
      if (uVar6 - param_2 == (uint)param_3[1]) {
        param_1 = param_1 + '\x01';
        uVar6 = param_2;
        break;
      }
      uVar8 = uVar8 + 1;
    } while (uVar8 != 8);
    iVar4 = iVar4 + 1;
    uVar7 = uVar6;
  } while( true );
}


