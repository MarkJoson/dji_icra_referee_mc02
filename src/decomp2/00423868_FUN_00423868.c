/* 00423868 FUN_00423868 */

void FUN_00423868(void)

{
  if (DAT_0049162c == 0) {
    FUN_00422af4(1);
  }
  else if (2 < DAT_0049162c) goto LAB_004238d8;
  FUN_004235ec(1,LIGHT_WHITE,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_004238d8:
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


