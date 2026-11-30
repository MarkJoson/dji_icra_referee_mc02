extern void dbgv(const char*,unsigned);
/* 004155e0 UiPageGetCurrent */

undefined4 UiPageGetCurrent(void)

{
  if (getenv("RM_NOPAGE")) return (void *)0;
  dbgv("gcur",(unsigned)DAT_0048aec4); return DAT_0048aec4;
}


