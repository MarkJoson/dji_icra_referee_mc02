/* 00424e00 FUN_00424e00 */

void FUN_00424e00(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
  }
  else if (2 < DAT_0049162c) goto LAB_00424e64;
  FUN_00423904(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
LAB_00424e64:
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


