/* 00424d8c FUN_00424d8c */

void FUN_00424d8c(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
  }
  else if (2 < DAT_0049163c) goto LAB_00424dd4;
  FUN_00423904(2,DAT_004913c4);
LAB_00424dd4:
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


