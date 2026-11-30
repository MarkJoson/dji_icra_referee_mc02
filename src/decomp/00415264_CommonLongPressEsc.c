/* 00415264 CommonLongPressEsc */

void CommonLongPressEsc(int page) /* page object whose long ESC returns to root page */

{
  if (page != 0) {
    p_ui_page_current = p_ui_page_root;
    *(uint *)(p_ui_page_root + 8) = *(uint *)(p_ui_page_root + 8) | 0x11;
  }
  return;
}


