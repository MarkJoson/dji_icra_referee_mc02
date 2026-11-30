/* 00415264 CommonLongPressEsc */

void CommonLongPressEsc(int param_1)

{
  if (param_1 != 0) {
    DAT_0048aec4 = DAT_0048aec0;
    *(uint *)(DAT_0048aec0 + 8) = *(uint *)(DAT_0048aec0 + 8) | 0x11;
  }
  return;
}


