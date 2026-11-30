/* 004460c0 autotest_port_get_systime_ms */

#define k_msec_per_sec 1000 /* milliseconds per second; also microseconds per millisecond */
#define k_clock_monotonic 1 /* CLOCK_MONOTONIC */

/* WARNING: Removing unreachable block (ram,0x0044115c) */

int autotest_port_get_systime_ms(void)

{
  int sec;
  int usec;
  
  /* Millisecond timestamp built from the monotonic clock. */
  get_systemtime(k_clock_monotonic,&sec);
  return sec * k_msec_per_sec + usec / k_msec_per_sec;
}


