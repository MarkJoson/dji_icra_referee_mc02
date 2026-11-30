/* 00416a60 FUN_00416a60 */

void FUN_00416a60(int param_1)

{
  int iVar1;
  byte bVar2;
  
  bVar2 = *(char *)(param_1 + 4) + 1;
  *(byte *)(param_1 + 4) = bVar2;
  iVar1 = get_ext_speed_mon_en();
  if ((int)(4 - (uint)(iVar1 == 0)) < (int)(uint)bVar2) {
    *(undefined1 *)(param_1 + 4) = 1;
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


