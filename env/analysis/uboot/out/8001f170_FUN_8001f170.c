/* 8001f170 FUN_8001f170 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8001f170(uint param_1)

{
  if ((param_1 & 0xf) != 0) {
    _DAT_b804006c = _DAT_b804006c | 2;
  }
  _DAT_b8040000 = ~param_1 & _DAT_b8040000;
  return;
}


