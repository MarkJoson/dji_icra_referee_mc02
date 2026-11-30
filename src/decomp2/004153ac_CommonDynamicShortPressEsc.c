/* 004153ac CommonDynamicShortPressEsc */

void CommonDynamicShortPressEsc(int param_1)

{
  CommonShortPressEsc();
  heap_free(*(undefined4 *)(param_1 + 0x14));
  heap_free(param_1);
  return;
}


