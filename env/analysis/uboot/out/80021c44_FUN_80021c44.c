/* 80021c44 FUN_80021c44 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80021c44(char param_1)

{
  if (param_1 == 10) {
    FUN_80021c44(0xd);
  }
  do {
  } while ((_DAT_b8020014 & 0x20) == 0);
  _DAT_b8020000 = (int)param_1;
  return;
}


