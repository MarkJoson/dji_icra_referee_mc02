/* 00443a6c stimer_get_period_tick */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

undefined4 stimer_get_period_tick(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_period_off);
}


