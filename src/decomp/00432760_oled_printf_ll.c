/* 00432760 oled_printf_ll */

void oled_printf_ll(uint param_1,uint param_2,uint param_3,char *param_4,undefined4 param_5)

{
  size_t sVar1;
  byte bVar2;
  uint uVar3;
  int iVar4;
  byte *pbVar5;
  uint uVar6;
  uint uVar7;
  
  param_3 = param_3 & 0xff;
  param_2 = param_2 & 0xff;
  if (param_3 == 0xc) {
    DAT_0049235c = &DAT_00492354;
  }
  else {
    if (param_3 != 0x10) {
      return;
    }
    DAT_0049235c = &DAT_00492350;
  }
  vsprintf(&DAT_004922d0,param_4,&param_5);
  sVar1 = strlen(&DAT_004922d0);
  if (param_3 == 0) {
    trap(0x1c00);
  }
  iVar4 = 0;
  pbVar5 = DAT_0049235c + param_2 / param_3;
  while( true ) {
    uVar3 = (sVar1 & 0xff) + iVar4 & 0xff;
    iVar4 = iVar4 + 1;
    if (*pbVar5 <= uVar3) break;
    (&DAT_004922d0)[uVar3] = 0x20;
  }
  (&DAT_004922d0)[uVar3] = 0;
  uVar3 = param_3 >> 1;
  if (uVar3 == 0) {
    trap(0x1c00);
  }
  bVar2 = (byte)sVar1;
  if (0x80 / uVar3 < (sVar1 & 0xff)) {
    bVar2 = (byte)(0x80 / uVar3);
  }
  *pbVar5 = bVar2;
  uVar7 = 0;
  while( true ) {
    uVar6 = param_1 & 0xff;
    if (0x5e < (byte)((&DAT_004922d0)[uVar7] - 0x20)) break;
    if ((int)(0x80 - uVar3) < (int)uVar6) {
      param_2 = param_2 + param_3 & 0xff;
      uVar6 = 0;
    }
    if ((int)(0x40 - param_3) < (int)param_2) {
      param_2 = 0;
      uVar6 = 0;
      oled_clear_ll(0);
    }
    param_1 = uVar6 + uVar3;
    oled_show_char(1,uVar6,param_2,(&DAT_004922d0)[uVar7],param_3,0);
    uVar7 = uVar7 + 1 & 0xff;
  }
  write(DAT_0048a2c0,&DAT_00492360,0x400);
  return;
}


