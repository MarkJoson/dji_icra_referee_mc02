/* 004410d4 get_systemtime */

#define k_nsec_per_usec 1000 /* nanoseconds per microsecond */

/* WARNING: Removing unreachable block (ram,0x00441104) */

void get_systemtime(clockid_t clock_id,__time_t *ts_out)

{
  unsigned char __pad16[16]; unsigned char __frame[1016];
#define now_ts (*( timespec * )( __frame + 0 ))
  /* Return seconds + microseconds since the given clock's epoch. */
  clock_gettime(clock_id,&now_ts);
  *ts_out = now_ts.tv_sec;
  ts_out[1] = now_ts.tv_nsec / k_nsec_per_usec;
  return;
}


