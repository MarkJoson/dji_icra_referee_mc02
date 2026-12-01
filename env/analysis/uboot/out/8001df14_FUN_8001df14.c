/* 8001df14 FUN_8001df14 */

undefined4 FUN_8001df14(int param_1,int param_2)

{
  if (param_1 == -3) {
    *(int *)(DAT_8002abb4 + -0x5eec) = param_2;
  }
  else if (param_1 < -2) {
    if (param_1 != -4) {
      return 0;
    }
    if (param_2 != 0) {
      return 0;
    }
    *(undefined4 *)(DAT_8002abb4 + -0x4390) = 0;
  }
  else if (param_1 == -2) {
    *(int *)(DAT_8002abb4 + -0x438c) = param_2;
  }
  else {
    if (param_1 != -1) {
      return 0;
    }
    *(int *)(DAT_8002abb4 + -0x5ee8) = param_2;
  }
  return 1;
}


