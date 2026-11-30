/* 00443d5c stimer_set_thread_period */

void stimer_set_thread_period(int param_1)

{
  DAT_0048a584 = param_1;
  DAT_0048a580 = param_1 * 1000;
  return;
}


