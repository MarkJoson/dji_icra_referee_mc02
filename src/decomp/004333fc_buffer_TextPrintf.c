/* 004333fc buffer_TextPrintf */

void buffer_TextPrintf(char param_1,uint param_2,byte param_3,undefined1 param_4,char *param_5,
                      undefined4 param_6)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  unsigned char __pad16[16]; unsigned char __frame[136];
#define local_b0 (*( byte (*)[128] )( __frame + 0 ))
  undefined1 *local_30;
  
  if (param_3 < 0xc) {
    param_3 = 0;
  }
  else if (param_3 < 0x18) {
    param_3 = 0xd;
  }
  else if (param_3 < 0x24) {
    param_3 = 0x1a;
  }
  else if (param_3 < 0x30) {
    param_3 = 0x27;
  }
  else if (param_3 < 0x3c) {
    param_3 = 0x34;
  }
  memset(local_b0,0,0x80);
  local_30 = (undefined1 *)&param_6;
  uVar1 = vsnprintf((char *)local_b0,0x80,param_5,local_30);
  iVar4 = 0;
  while (iVar4 < (int)(uVar1 & 0xff)) {
    uVar3 = (uint)local_b0[iVar4];
    uVar2 = (param_2 & 0xff) + iVar4 * 6;
    if (uVar3 - 0x20 < 0x5e) {
      oled_show_char(param_1,uVar2 & 0xff,param_3,uVar3,0xc,param_4);
      iVar4 = iVar4 + 1;
    }
    else {
      buffer_ShowChinese1212
                (param_1,(int)(uVar2 * 0x1000000) >> 0x18,(int)(char)param_3,param_4,
                 local_b0 + iVar4);
      iVar4 = iVar4 + 2;
    }
  }
  if (param_1 == '\x01') {
    oled_refresh_ll();
  }
  return;
}


