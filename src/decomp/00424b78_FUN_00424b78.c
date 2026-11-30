/* 00424b78 FUN_00424b78 */

void FUN_00424b78(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
    FUN_00423904(1,LIGHT_WHITE);
  }
  else if (DAT_0049162c < 3) {
    FUN_00423904(1,LIGHT_WHITE);
    DAT_00489614 = DAT_004914ec;
  }
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


