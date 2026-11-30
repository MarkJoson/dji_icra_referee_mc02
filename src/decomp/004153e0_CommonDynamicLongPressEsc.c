/* 004153e0 CommonDynamicLongPressEsc */

void CommonDynamicLongPressEsc(int param_1)

{
  CommonLongPressEsc();
  heap_free(*(undefined4 *)(param_1 + 0x14));
  heap_free(param_1);
  return;
}


