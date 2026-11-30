extern void dbgv(const char*,unsigned);
/* 0041bcd8 UI_EnterGameArea */

void UI_EnterGameArea(void)

{
  unsigned e_slot=0,e_ra0=0;
  { unsigned spv; __asm__ volatile("move %0,$29":"=r"(spv)); e_slot = spv + 44; e_ra0 = *(volatile unsigned *)e_slot; dbgv("ent_ra0",e_ra0); }
  UI_Init(1);
  if (*(volatile unsigned *)e_slot != e_ra0) { dbgv("ent_chg1",*(volatile unsigned *)e_slot); }
  UiPageResumeMain();
  if (*(volatile unsigned *)e_slot != e_ra0) { dbgv("ent_chg2",*(volatile unsigned *)e_slot); }
  return;
}


