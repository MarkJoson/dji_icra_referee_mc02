/* 00423bc0 FUN_00423bc0 */

void FUN_00423bc0(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
    FUN_00423904(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (DAT_0049163c < 3) {
    FUN_004235ec(2,LIGHT_YELLOW,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500)
    ;
  }
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


