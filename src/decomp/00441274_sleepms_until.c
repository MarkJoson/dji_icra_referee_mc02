/* 00441274 sleepms_until */

#define k_usec_per_msec 1000 /* microseconds per millisecond */

void sleepms_until(undefined4 clock_id,int_u *start_ts,int target_ms)

{
  int elapsed_us;
  uint remaining_us;
  
  /* Sleep for the remaining time until target_ms, then refresh start_ts. */
  elapsed_us = get_timediff_us(clock_id,start_ts);
  remaining_us = target_ms * k_usec_per_msec - elapsed_us;
  sleepus(remaining_us & (int)~remaining_us >> 0x1f);
  get_systemtime(clock_id,start_ts);
  return;
}


