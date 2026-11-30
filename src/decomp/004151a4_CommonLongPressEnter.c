/* 004151a4 CommonLongPressEnter */

void CommonLongPressEnter(int page) /* long press enter: target page = long-press-enter table[selected index] */

{
  int target_page; /* target_page: subpage opened by long ENTER */
  
  target_page = *(int_u *)(page + (*(byte *)(page + 4) + 0x24) * 4 + 4);
  if (target_page == 0) {
    *(uint *)(page + 8) = *(uint *)(page + 8) | 8;
    return;
  }
  p_ui_page_current = target_page;
  *(int_u *)(target_page + 0xc) = page;
  *(bool *)(target_page + 4) = *(char *)(target_page + 5) != '\0';
  *(uint *)(target_page + 8) = *(uint *)(target_page + 8) | 0x11;
  return;
}


