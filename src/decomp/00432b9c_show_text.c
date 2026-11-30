/* 00432b9c show_text */

void show_text(uint param_1,uint param_2,undefined1 param_3,undefined4 param_4)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  undefined4 local_resc;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define local_a0 (*( byte (*)[128] )( __frame + 0 ))
  undefined4 *local_20;
  
  local_resc = param_4;
  memset(local_a0,0,0x80);
  local_20 = &local_resc;
  uVar1 = vsnprintf((char *)local_a0,0x80,"%s",local_20);
  uVar3 = uVar1 & 0xff;
  if ((param_1 & 0xff) < (uVar1 & 0xff)) {
    uVar3 = param_1 & 0xff;
  }
  iVar2 = 0;
  while (iVar2 < (int)uVar3) {
    uVar1 = (uint)local_a0[iVar2];
    if (uVar1 - 0x20 < 0x5e) {
      oled_show_char(0,(param_2 & 0xff) + iVar2 * 6 & 0xff,param_3,uVar1,0xc,0);
      iVar2 = iVar2 + 1;
    }
    else {
      buffer_ShowChinese1212(0,(param_2 & 0xff) + iVar2 * 6,param_3,0,local_a0 + iVar2);
      iVar2 = iVar2 + 2;
    }
  }
  return;
}


