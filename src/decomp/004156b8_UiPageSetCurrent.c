/* 004156b8 UiPageSetCurrent */

void UiPageSetCurrent(int page) /* page: page to make current */

{
  int new_current; /* page becoming current */
  
  new_current = page;
  *(int_u *)(page + 0xc) = p_ui_page_current;
  p_ui_page_current = new_current;
  *(bool *)(page + 4) = *(char *)(page + 5) != '\0';
  *(uint *)(page + 8) = *(uint *)(page + 8) | 1;
  return;
}


