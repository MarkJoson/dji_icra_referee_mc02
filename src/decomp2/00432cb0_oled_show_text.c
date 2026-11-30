/* 00432cb0 oled_show_text */

/* WARNING: Removing unreachable block (ram,0x00432d00) */

void oled_show_text(uint param_1,undefined4 param_2,uint param_3,uint param_4,byte param_5,
                   char *param_6)

{
  size_t sVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  
  param_1 = param_1 & 0xff;
  sVar1 = strlen(param_6);
  uVar5 = (param_3 & 0xff) / 6;
  uVar6 = (sVar1 & 0xff) / uVar5;
  if (uVar5 == 0) {
    trap(0x1c00);
  }
  if ((sVar1 & 0xff) % uVar5 != 0) {
    uVar6 = uVar6 + 1 & 0xff;
  }
  if (uVar6 == 1) {
    param_1 = param_1 + (int)((param_3 & 0xff) + (sVar1 & 0xff) * -6) / 2 & 0xff;
  }
  uVar3 = (int)((param_4 & 0xff) + (uVar6 - 1) * (-0xc - (uint)param_5) + -0xc) / 2;
  for (uVar2 = 0; uVar4 = uVar3 & 0xff, uVar2 != uVar6; uVar2 = uVar2 + 1 & 0xff) {
    uVar3 = uVar4 + (param_5 + 0xc & 0xff);
    show_text(uVar5,param_1,uVar4,param_6);
    param_6 = param_6 + uVar5;
  }
  return;
}


