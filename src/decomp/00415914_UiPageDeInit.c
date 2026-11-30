/* 00415914 UiPageDeInit */

void UiPageDeInit(int param_1)

{
  if (param_1 != 0) {
    if (*(int_u *)(param_1 + 0x194) == 0) {
      *(code **)(param_1 + 0x194) = CommonUiRefresh;
    }
    if (*(int_u *)(param_1 + 0x19c) == 0) {
      *(code **)(param_1 + 0x19c) = CommonShortPressEnter;
    }
    if (*(int_u *)(param_1 + 0x1a4) == 0) {
      *(code **)(param_1 + 0x1a4) = CommonShortPressEsc;
    }
    if (*(int_u *)(param_1 + 0x1ac) == 0) {
      *(code **)(param_1 + 0x1ac) = CommonShortPressUp;
    }
    if (*(int_u *)(param_1 + 0x1b4) == 0) {
      *(code **)(param_1 + 0x1b4) = CommonShortPressDown;
    }
    if (*(int_u *)(param_1 + 0x198) == 0) {
      *(code **)(param_1 + 0x198) = CommonLongPressEnter;
    }
    if (*(int_u *)(param_1 + 0x1a0) == 0) {
      *(code **)(param_1 + 0x1a0) = CommonLongPressEsc;
    }
    if (*(int_u *)(param_1 + 0x1a8) == 0) {
      *(code **)(param_1 + 0x1a8) = CommonLongPressUp;
    }
    if (*(int_u *)(param_1 + 0x1b0) == 0) {
      *(code **)(param_1 + 0x1b0) = CommonLongPressDown;
    }
  }
  return;
}


