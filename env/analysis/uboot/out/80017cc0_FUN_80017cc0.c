/* 80017cc0 FUN_80017cc0 */

int FUN_80017cc0(uint param_1)

{
  param_1 = param_1 >> 0x10;
  if (param_1 == 0x20) {
    return DAT_8002abb4 + -0x5f3c;
  }
  if (param_1 < 0x21) {
    if (param_1 == 0x1c) {
      return DAT_8002abb4 + -0x5f1c;
    }
    if (param_1 == 0x1f) {
      return DAT_8002abb4 + -0x5f18;
    }
    if (param_1 == 1) {
      return DAT_8002abb4 + -0x5f48;
    }
  }
  else {
    if (param_1 == 200) {
      return DAT_8002abb4 + -0x5f28;
    }
    if (param_1 == 0xef) {
      return DAT_8002abb4 + -0x5f50;
    }
    if (param_1 == 0xc2) {
      return DAT_8002abb4 + -0x5f34;
    }
  }
  return DAT_8002abb4 + -0x701c;
}


