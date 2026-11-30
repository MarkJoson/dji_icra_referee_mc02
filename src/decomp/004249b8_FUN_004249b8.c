/* 004249b8 FUN_004249b8 */

void FUN_004249b8(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
  }
  else if (2 < DAT_0049162c) goto LAB_00424a00;
  FUN_00423904(1,LIGHT_YELLOW);
LAB_00424a00:
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


