/* 00443d5c stimer_set_thread_period */

#define k_usec_per_msec 1000 /* microseconds per millisecond */

void stimer_set_thread_period(int period_ms)

{
  g_stimer_tick_ms = period_ms;
  g_stimer_thread_sleep_us = period_ms * k_usec_per_msec;
  return;
}


