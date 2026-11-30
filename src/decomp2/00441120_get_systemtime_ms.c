/* 00441120 get_systemtime_ms */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int get_systemtime_ms(undefined4 param_1)

{
  int local_10;
  int local_c;
  
  get_systemtime(param_1,&local_10);
  return local_10 * 1000 + local_c / 1000;
}


