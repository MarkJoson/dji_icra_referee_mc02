/* 004153ac CommonDynamicShortPressEsc */

void CommonDynamicShortPressEsc(int page) /* heap-allocated dynamic page freed on short ESC */

{
  CommonShortPressEsc();
  heap_free(*(undefined4 *)(page + 0x14));
  heap_free(page);
  return;
}


