/* 0044121c sleepus_until */

void sleepus_until(undefined4 clock_id,int_u *start_ts,int target_us)

{
  int elapsed_us;
  
  /* Sleep for the remaining time until target_us, then refresh start_ts. */
  elapsed_us = get_timediff_us(clock_id,start_ts);
  sleepus(target_us - elapsed_us & ~(target_us - elapsed_us) >> 0x1f);
  get_systemtime(clock_id,start_ts);
  return;
}


