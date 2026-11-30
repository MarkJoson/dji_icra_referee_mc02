/* 004237cc FUN_004237cc */

void FUN_004237cc(void)

{
  if (DAT_0049163c == 0) {
    FUN_00422af4(2);
  }
  else if (2 < DAT_0049163c) goto LAB_0042383c;
  FUN_004235ec(2,LIGHT_GREEN,
               ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,500);
LAB_0042383c:
  DAT_0049163c = DAT_0049163c + 1;
  if (DAT_0049163c == -1) {
    DAT_0049163c = 1;
  }
  return;
}


