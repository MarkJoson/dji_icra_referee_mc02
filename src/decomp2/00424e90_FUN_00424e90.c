/* 00424e90 FUN_00424e90 */

void FUN_00424e90(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
  }
  else if (2 < DAT_0049163c) goto LAB_00424ef4;
  FUN_00423904(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424ef4:
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


