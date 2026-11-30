/* 00424b04 FUN_00424b04 */

void FUN_00424b04(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
  }
  else if (2 < DAT_0049163c) goto LAB_00424b4c;
  FUN_00423904(2,LIGHT_GREEN);
LAB_00424b4c:
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


