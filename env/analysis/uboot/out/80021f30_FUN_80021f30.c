/* 80021f30 FUN_80021f30 */

void FUN_80021f30(int param_1)

{
  int iVar1;
  
  if (param_1 == 0) {
    return;
  }
  if ((PRId & 0xff00) == 0x9300) {
    iVar1 = DAT_8002abb4 + -0x66a8;
  }
  else if ((PRId & 0xff00) == 0x9700) {
    iVar1 = DAT_8002abb4 + -0x669c;
  }
  else {
    iVar1 = DAT_8002abb4 + -0x6690;
  }
  FUN_800232a8(param_1,iVar1);
  return;
}


