/* 80020b6c FUN_80020b6c */

void FUN_80020b6c(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 1) {
    uVar1 = 0x20000000;
  }
  else if (param_1 == 0) {
    uVar1 = 0x10000000;
  }
  else if (param_1 == 2) {
    uVar1 = 0x40000000;
  }
  else {
    uVar1 = 0x10000000;
  }
  *(undefined4 *)(DAT_8002abb4 + -0x5eb0) = uVar1;
  return;
}


