/* 80021300 FUN_80021300 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_80021300(uint param_1,int param_2)

{
  if (0x1f < param_1) {
    param_1 = (param_1 - 0x1f) * 0x100 | param_1 & 0x1f;
  }
  _DAT_b800001c = param_1;
  _DAT_b8000020 = param_1;
  if (param_2 == 0x20) {
    _DAT_b8000024 = param_1;
    _DAT_b8000028 = param_1;
  }
  return;
}


