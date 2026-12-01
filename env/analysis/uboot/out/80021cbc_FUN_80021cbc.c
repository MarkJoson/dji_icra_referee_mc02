/* 80021cbc FUN_80021cbc */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint FUN_80021cbc(void)

{
  int iVar1;
  
  do {
    iVar1 = FUN_80021cac();
  } while (iVar1 == 0);
  return _DAT_b8020000 & 0xff;
}


