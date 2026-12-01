/* 00010280 OLED_Clear */

void OLED_Clear(int param_1)

{
  undefined1 *puVar1;
  int iVar2;
  
  puVar1 = &DAT_000111f4;
  iVar2 = 0;
  do {
    do {
      if (param_1 == 1) {
        puVar1[iVar2] = 0xff;
      }
      else if (param_1 == 0) {
        puVar1[iVar2] = 0;
      }
      else if (param_1 == 2) {
        puVar1[iVar2] = ~puVar1[iVar2];
      }
      iVar2 = iVar2 + 8;
    } while (iVar2 != 0x400);
    puVar1 = puVar1 + 1;
    iVar2 = 0;
  } while (puVar1 != &DAT_000111fc);
  return;
}


