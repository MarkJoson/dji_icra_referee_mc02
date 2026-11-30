/* 004410d4 get_systemtime */

/* WARNING: Removing unreachable block (ram,0x00441104) */

void get_systemtime(clockid_t param_1,__time_t *param_2)

{
  timespec local_10;
  
  clock_gettime(param_1,&local_10);
  *param_2 = local_10.tv_sec;
  param_2[1] = local_10.tv_nsec / 1000;
  return;
}


