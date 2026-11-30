/* 00415914 UiPageDeInit */

void UiPageDeInit(int page) /* page: page object to fill with default callbacks */

{
  if (page != 0) {
    if (*(int_u *)(page + 0x194) == 0) {
      *(code **)(page + 0x194) = CommonUiRefresh;
    }
    if (*(int_u *)(page + 0x19c) == 0) {
      *(code **)(page + 0x19c) = CommonShortPressEnter;
    }
    if (*(int_u *)(page + 0x1a4) == 0) {
      *(code **)(page + 0x1a4) = CommonShortPressEsc;
    }
    if (*(int_u *)(page + 0x1ac) == 0) {
      *(code **)(page + 0x1ac) = CommonShortPressUp;
    }
    if (*(int_u *)(page + 0x1b4) == 0) {
      *(code **)(page + 0x1b4) = CommonShortPressDown;
    }
    if (*(int_u *)(page + 0x198) == 0) {
      *(code **)(page + 0x198) = CommonLongPressEnter;
    }
    if (*(int_u *)(page + 0x1a0) == 0) {
      *(code **)(page + 0x1a0) = CommonLongPressEsc;
    }
    if (*(int_u *)(page + 0x1a8) == 0) {
      *(code **)(page + 0x1a8) = CommonLongPressUp;
    }
    if (*(int_u *)(page + 0x1b0) == 0) {
      *(code **)(page + 0x1b0) = CommonLongPressDown;
    }
  }
  return;
}


