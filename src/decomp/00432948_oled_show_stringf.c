/* 00432948 oled_show_stringf */

void oled_show_stringf(uint param_1,uint param_2,uint param_3,undefined1 param_4,char *param_5,
                      undefined4 param_6)

{
  uint uVar1;
  uint uVar2;
  byte *pbVar3;
  unsigned char __pad16[16]; unsigned char __frame[270];
#define local_b0 (*( byte (*)[127] )( __frame + 0 ))
#define local_31 (*( undefined1 * )( __frame + 127 ))

  undefined1 *local_30;
  
  param_3 = param_3 & 0xff;
  param_2 = param_2 & 0xff;
  local_30 = (undefined1 *)&param_6;
  uVar1 = (param_1 & 0xff) + 2;
  vsnprintf((char *)local_b0,0x80,param_5,local_30);
  local_31 = 0;
  pbVar3 = local_b0;
  while( true ) {
    uVar2 = uVar1 & 0xff;
    if (0x5e < *pbVar3 - 0x20) break;
    if ((int)(0x80 - (param_3 >> 1)) < (int)uVar2) {
      param_2 = param_2 + param_3 & 0xff;
      uVar2 = 0;
    }
    if ((int)(0x40 - param_3) < (int)param_2) {
      param_2 = 0;
      uVar2 = 0;
    }
    uVar1 = uVar2 + (param_3 >> 1);
    oled_show_char(0,uVar2,param_2,(uint)*pbVar3,param_3,param_4);
    pbVar3 = pbVar3 + 1;
  }
  return;
}


