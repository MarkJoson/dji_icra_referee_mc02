/* 00424aa0 FUN_00424aa0 */

void FUN_00424aa0(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
    FUN_00423904(1,LIGHT_GREEN);
  }
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


