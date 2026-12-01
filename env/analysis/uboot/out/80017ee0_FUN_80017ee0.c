/* 80017ee0 FUN_80017ee0 */

void FUN_80017ee0(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  if (param_1 == 8) {
    iVar1 = DAT_8002abb4 + -0x6fe4;
  }
  else if (param_1 < 9) {
    if (param_1 == 1) {
      iVar1 = DAT_8002abb4 + -0x7014;
    }
    else {
      if (param_1 != 2) {
        if (param_1 == 0) {
          return;
        }
        goto LAB_80017fac;
      }
      iVar1 = DAT_8002abb4 + -0x6ff8;
    }
  }
  else if (param_1 == 0x20) {
    iVar1 = DAT_8002abb4 + -0x6fc8;
  }
  else if (param_1 < 0x21) {
    if (param_1 != 0x10) {
LAB_80017fac:
      FUN_8001730c(DAT_8002abb4 + -0x6f70,DAT_8002abb4 + -0x6f58,0xb6,param_1);
      return;
    }
    iVar1 = DAT_8002abbc + 0x718c;
  }
  else if (param_1 == 0x40) {
    iVar1 = DAT_8002abb4 + -0x6fac;
  }
  else {
    if (param_1 != 0x80) goto LAB_80017fac;
    iVar1 = DAT_8002abb4 + -0x6f94;
  }
  FUN_8001730c(iVar1,param_2,param_3,param_1);
  return;
}


