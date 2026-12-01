/* 8001f1a4 FUN_8001f1a4 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_8001f1a4(char param_1)

{
  char cVar1;
  
  cVar1 = '\b';
  do {
    _DAT_b8040010 = 2;
    if (-1 < param_1) {
      _DAT_b8040010 = 1;
    }
    _DAT_b804000c = 2;
    param_1 = param_1 << 1;
    cVar1 = cVar1 + -1;
  } while (cVar1 != '\0');
  return;
}


