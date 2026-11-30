/* 0043263c oled_show_string */

void oled_show_string(int param_1,uint param_2,byte *param_3,uint param_4,char param_5)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  param_4 = param_4 & 0xff;
  uVar1 = param_1 + 2;
  uVar3 = param_4 >> 1;
  param_2 = param_2 & 0xff;
  while( true ) {
    uVar2 = uVar1 & 0xff;
    if (0x5e < *param_3 - 0x20) break;
    if ((int)(0x80 - uVar3) < (int)uVar2) {
      param_2 = param_2 + param_4 & 0xff;
      uVar2 = 0;
    }
    if ((int)(0x40 - param_4) < (int)param_2) {
      param_2 = 0;
      uVar2 = 0;
    }
    uVar1 = uVar2 + uVar3;
    oled_show_char(0,uVar2,param_2,(uint)*param_3,param_4,param_5);
    param_3 = param_3 + 1;
  }
  if (param_5 == '\x01') {
    for (; (int)uVar2 < (int)(0x80 - uVar3); uVar2 = uVar2 + uVar3 & 0xff) {
      oled_show_char(0,uVar2,param_2,0x20,param_4,1);
    }
  }
  return;
}


