/* 00433304 buffer_rendeText */

void buffer_rendeText(undefined1 param_1,char param_2,undefined1 param_3,char param_4,byte param_5,
                     int param_6)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  while (iVar3 < (int)(uint)param_5) {
    uVar2 = (uint)*(byte *)(param_6 + iVar3);
    uVar1 = iVar3 * 6 + (int)param_2;
    if (uVar2 - 0x20 < 0x5e) {
      oled_show_char(param_1,uVar1 & 0xff,param_3,uVar2,0xc,param_4);
      iVar3 = iVar3 + 1;
    }
    else {
      buffer_ShowChinese1212
                (param_1,(int)(uVar1 * 0x1000000) >> 0x18,(int)param_4,param_3,
                 (byte *)(param_6 + iVar3));
      iVar3 = iVar3 + 2;
    }
  }
  return;
}


