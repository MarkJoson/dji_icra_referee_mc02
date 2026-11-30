/* 00424d0c FUN_00424d0c */

void FUN_00424d0c(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
    FUN_00423904(2,LIGHT_WHITE);
  }
  else if (7 < DAT_0049163c) {
    FUN_00422af4(2);
  }
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


