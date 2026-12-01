/* 00010658 FUN_00010658 */

undefined4 FUN_00010658(undefined4 param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  
  if (param_2 == 0x20006b01) {
    OLED_Clear(0);
    uVar4 = 0;
    do {
      for (iVar3 = 0; iVar3 != 0x80; iVar3 = iVar3 + 1) {
        uVar5 = 0;
        cVar6 = (&LOGO_BMP)[iVar3 * 8 + (uVar4 >> 3)];
        do {
          uVar2 = uVar5 + uVar4;
          uVar5 = uVar5 + 1 & 0xff;
          OLED_DrawPoint((int)(char)iVar3,uVar2 & 0xff,cVar6 < '\0');
          cVar6 = cVar6 << 1;
        } while (uVar5 != 8);
      }
      uVar4 = uVar4 + 8 & 0xff;
    } while (uVar4 != 0x40);
  }
  else {
    if (0x20006b01 < param_2) {
      if (param_2 == 0x20006b02) {
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
        if (param_2 != 0x20006b03) goto LAB_000107a4;
      }
      gpio_set_value(0x11,uVar1);
      return 0;
    }
    if (param_2 != 0x20006b00) {
LAB_000107a4:
      printk("###Unknown command: magic 0x%02X, number %d###\n",(param_2 & 0xffff) >> 8,
             param_2 & 0xff);
      return 0xffffffea;
    }
    FUN_000102f4();
    OLED_Clear(1);
  }
  OLED_RefreshGram();
  return 0;
}


