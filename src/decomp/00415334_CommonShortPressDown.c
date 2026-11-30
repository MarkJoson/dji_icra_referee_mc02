/* 00415334 CommonShortPressDown */

void CommonShortPressDown(int param_1)

{
  if (*(byte *)(param_1 + 4) < *(byte *)(param_1 + 5)) {
    *(byte *)(param_1 + 4) = *(byte *)(param_1 + 4) + 1;
  }
  else {
    *(bool *)(param_1 + 4) = *(byte *)(param_1 + 5) != 0;
  }
  *(uint *)(param_1 + 8) = *(uint *)(param_1 + 8) | 1;
  return;
}


