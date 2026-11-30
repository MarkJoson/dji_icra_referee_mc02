/* 00415334 CommonShortPressDown */

void CommonShortPressDown(int page) /* page object; moves selection down with wrap */

{
  if (*(byte *)(page + 4) < *(byte *)(page + 5)) {
    *(byte *)(page + 4) = *(byte *)(page + 4) + 1;
  }
  else {
    *(bool *)(page + 4) = *(byte *)(page + 5) != 0;
  }
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}


