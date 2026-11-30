/* 004410d4 get_systemtime */

/* WARNING: Removing unreachable block (ram,0x00441104) */

void get_systemtime(clockid_t param_1,__time_t *param_2)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define local_10 (*( timespec * )( __frame + 0 ))
  clock_gettime(param_1,&local_10);
  *param_2 = local_10.tv_sec;
  param_2[1] = local_10.tv_nsec / 1000;
  return;
}


