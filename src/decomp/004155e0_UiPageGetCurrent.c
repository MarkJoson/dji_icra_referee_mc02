extern void dbgv(const char*,unsigned);
/* 004155e0 UiPageGetCurrent */

undefined4 UiPageGetCurrent(void)

{
  if (getenv("RM_NOPAGE")) return (void *)0;
  dbgv("gcur",(unsigned)p_ui_page_current); return p_ui_page_current;
}


