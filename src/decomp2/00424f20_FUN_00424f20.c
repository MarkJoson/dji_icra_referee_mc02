/* 00424f20 FUN_00424f20 */

void FUN_00424f20(void)

{
  int iVar1;
  
  if ((DAT_0049162c & 1) == 0) {
    FUN_00422af4(1);
    iVar1 = DAT_004913c4;
  }
  else {
    iVar1 = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
  }
  FUN_00423904(1,iVar1);
  if (1 < DAT_0049162c) {
    DAT_00489868 = DAT_00489868 & 0xfeffffff;
  }
  DAT_0049162c = DAT_0049162c + 1;
  if (DAT_0049162c == -1) {
    DAT_0049162c = 1;
  }
  return;
}


