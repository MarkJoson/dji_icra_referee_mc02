/* 004324e0 oled_show_num */

/* WARNING: Removing unreachable block (ram,0x00432598) */

void oled_show_num(char param_1,undefined1 param_2,uint param_3,uint param_4,byte param_5)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  char cVar4;
  int iVar5;
  uint uVar6;
  char cVar7;
  int iVar8;
  
  uVar6 = 0;
  bVar1 = false;
  iVar8 = (param_4 & 0xff) - 1;
  cVar7 = param_1;
  do {
    if ((param_4 & 0xff) <= (uVar6 & 0xff)) {
      return;
    }
    uVar3 = iVar8 - (uVar6 & 0xff) & 0xff;
    uVar2 = 1;
    while (uVar3 = uVar3 - 1 & 0xff, uVar3 != 0xff) {
      uVar2 = uVar2 * 10;
    }
    if ((uVar2 & 0xffff) == 0) {
      trap(0x1c00);
    }
    uVar2 = (param_3 / (uVar2 & 0xffff)) % 10;
    if ((bVar1) || (iVar8 <= (int)uVar6)) {
LAB_004325d8:
      iVar5 = uVar2 + 0x30;
      cVar4 = param_1;
    }
    else {
      if (uVar2 != 0) {
        bVar1 = true;
        goto LAB_004325d8;
      }
      iVar5 = 0x20;
      cVar4 = cVar7;
    }
    uVar6 = uVar6 + 1;
    oled_show_char(0,cVar4,param_2,iVar5,param_5,0);
    cVar7 = cVar7 + (param_5 >> 1);
    param_1 = param_1 + (param_5 >> 1);
  } while( true );
}


