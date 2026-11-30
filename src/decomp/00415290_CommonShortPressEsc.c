/* 00415290 CommonShortPressEsc */

void CommonShortPressEsc(int page) /* page object whose short ESC returns to parent page */

{
  if (page != 0) {
    if (*(int_u *)(page + 0xc) != 0) {
      p_ui_page_current = *(int_u *)(page + 0xc);
    }
    *(uint *)(p_ui_page_current + 8) = *(uint *)(p_ui_page_current + 8) | 0x11;
  }
  return;
}


