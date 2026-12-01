/* 000101d4 OLED_RefreshGram */

void OLED_RefreshGram(void)

{
  undefined1 *puVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = 0xb0;
  do {
    OLED_WriteByte(iVar2,0);
    OLED_WriteByte(0x10,0);
    OLED_WriteByte(2,0);
    iVar3 = 0;
    puVar1 = (undefined1 *)(iVar2 + 0x11144);
    do {
      iVar3 = iVar3 + 8;
      OLED_WriteByte(*puVar1,1);
      puVar1 = (undefined1 *)(iVar2 + 0x11144) + iVar3;
    } while (iVar3 != 0x400);
    iVar2 = iVar2 + 1;
  } while (iVar2 != 0xb8);
  return;
}


