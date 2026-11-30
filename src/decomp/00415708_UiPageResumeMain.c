/* 00415708 UiPageResumeMain */

void UiPageResumeMain(void)

{
  p_ui_page_current = p_ui_page_root;
  *(uint *)(p_ui_page_root + 8) = *(uint *)(p_ui_page_root + 8) | 1;
  return;
}


