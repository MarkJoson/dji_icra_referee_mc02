/* 0042c440 FUN_0042c440 */

undefined4 FUN_0042c440(uint param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar1 = 5;
  if (param_1 != 5) {
    if (param_1 < 6) {
      if (param_1 == 2) {
        return 3;
      }
      uVar2 = 1;
      if (param_1 < 3) {
        uVar1 = 2;
      }
      else {
        if (param_1 == 3) {
          return 4;
        }
        uVar1 = 6;
        uVar2 = 4;
      }
    }
    else {
      if (param_1 == 0x42) {
        return 9;
      }
      uVar2 = 0x41;
      if (param_1 < 0x43) {
        uVar1 = 8;
      }
      else {
        if (param_1 == 0x43) {
          return 10;
        }
        uVar1 = 7;
        uVar2 = 0x80;
      }
    }
    if (param_1 != uVar2) {
      return 0;
    }
  }
  return uVar1;
}


