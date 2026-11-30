/* 004460c0 autotest_port_get_systime_ms */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int autotest_port_get_systime_ms(void)

{
  int iStack_10;
  int iStack_c;
  
  get_systemtime(1,&iStack_10);
  return iStack_10 * 1000 + iStack_c / 1000;
}


