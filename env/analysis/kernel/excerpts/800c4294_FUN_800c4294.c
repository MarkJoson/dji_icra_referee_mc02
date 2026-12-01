/* 800c4294 FUN_800c4294 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_800c4294(void)

{
  int iVar1;
  
  if ((int)(_DAT_8038d0fc << 0x1e) < 0) {
    FUN_801613ac(0,_DAT_8038d0f4);
    iVar1 = _DAT_8038d0f4;
  }
  else {
    FUN_8027b198(&DAT_802ea80c);
    FUN_801613ac(DAT_80324b6c * _DAT_8038d100,_DAT_8038d0f4 + 4);
    iVar1 = _DAT_8038d0f4 + 4;
  }
  FUN_80160ef4(iVar1);
  _DAT_8038d0fc = _DAT_8038d0fc & 0xfffffffc;
  return 0;
}


