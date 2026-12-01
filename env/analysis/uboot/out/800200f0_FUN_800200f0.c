/* 800200f0 FUN_800200f0 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_800200f0(int param_1)

{
  uint uVar1;
  int iVar2;
  
  if (param_1 == 0) {
    return;
  }
  uVar1 = _DAT_b8060090 & 0xfff0;
  if (uVar1 == 0x1120) {
    iVar2 = DAT_8002abb4 + -0x6804;
  }
  else if (uVar1 == 0x2120) {
    iVar2 = DAT_8002abb4 + -0x67f4;
  }
  else {
    if (uVar1 != 0x120) {
      FUN_800232a8(param_1,DAT_8002abb4 + -0x701c,_DAT_b8060090 & 0xf);
      return;
    }
    iVar2 = DAT_8002abb4 + -0x6814;
  }
  FUN_800232a8(param_1,iVar2,_DAT_b8060090 & 0xf);
  return;
}


