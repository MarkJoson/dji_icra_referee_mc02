/* 004153e0 CommonDynamicLongPressEsc */

void CommonDynamicLongPressEsc(int page) /* heap-allocated dynamic page freed on long ESC */

{
  CommonLongPressEsc();
  heap_free(*(undefined4 *)(page + 0x14));
  heap_free(page);
  return;
}


