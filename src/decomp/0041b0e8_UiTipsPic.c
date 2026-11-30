/* 0041b0e8 UiTipsPic */

void UiTipsPic(undefined4 param_1,undefined4 param_2,ushort *param_3,int param_4,char param_5)

{
  uint uVar1;
  uint uVar2;
  undefined1 auStack_b8 [152];
  ushort *local_20;
  
  local_20 = param_3;
  oled_clear(0);
  uVar1 = 0;
  if (*local_20 < 0x80) {
    uVar1 = (int)(0x80 - (uint)*local_20) >> 1 & 0xff;
  }
  uVar2 = 0xd;
  if (local_20[1] < 0x33) {
    uVar2 = ((int)(0x33 - (uint)local_20[1]) >> 1) + 0xdU & 0xff;
  }
  oled_show_picture(uVar1,uVar2,local_20,0);
  scroll_text(auStack_b8,0,0,0x80,2,100,"%s",param_2);
  oled_refresh();
  for (; 0 < param_4; param_4 = param_4 + -100) {
    FUN_004164d8(100,(int)param_5);
    scroll_text_refresh(auStack_b8);
    oled_refresh();
  }
  UiPageSetEvent(param_1,1);
  return;
}


