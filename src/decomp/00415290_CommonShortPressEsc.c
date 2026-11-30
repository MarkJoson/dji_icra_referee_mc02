/* 00415290 CommonShortPressEsc */

void CommonShortPressEsc(int param_1)

{
  if (param_1 != 0) {
    if (*(int_u *)(param_1 + 0xc) != 0) {
      DAT_0048aec4 = *(int_u *)(param_1 + 0xc);
    }
    *(uint *)(DAT_0048aec4 + 8) = *(uint *)(DAT_0048aec4 + 8) | 0x11;
  }
  return;
}


