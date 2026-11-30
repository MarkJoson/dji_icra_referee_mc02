/* 00416afc FUN_00416afc */

void FUN_00416afc(int param_1)

{
  char cVar2;
  int iVar1;
  
  cVar2 = *(char *)(param_1 + 4) + -1;
  *(char *)(param_1 + 4) = cVar2;
  if (cVar2 == '\0') {
    iVar1 = get_ext_speed_mon_en();
    *(char *)(param_1 + 4) = '\x04' - (iVar1 == 0);
  }
  if (*(char *)(param_1 + 4) == '\x03') {
    DAT_0048b268 = 0;
    DAT_0048b2e8 = 0;
    DAT_0048b2f0 = 0;
    DAT_0048b2f4 = 0;
    scroll_text_clear(&DAT_0048b040);
  }
  UiPageSetEvent(param_1,1);
  return;
}


