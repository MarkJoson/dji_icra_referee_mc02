/* 00424a2c FUN_00424a2c */

void FUN_00424a2c(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
  }
  else if (2 < DAT_0049163c) goto LAB_00424a74;
  FUN_00423904(2,LIGHT_YELLOW);
LAB_00424a74:
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


