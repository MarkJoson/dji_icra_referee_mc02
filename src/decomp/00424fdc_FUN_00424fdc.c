/* 00424fdc FUN_00424fdc */

void FUN_00424fdc(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
    FUN_00423904(1,LIGHT_WHITE);
  }
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


