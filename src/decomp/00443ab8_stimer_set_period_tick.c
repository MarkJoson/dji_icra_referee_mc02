/* 00443ab8 stimer_set_period_tick */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

void stimer_set_period_tick(int timer,undefined4 ticks)

{
  if (timer != 0) {
    *(undefined4 *)(timer + k_stimer_period_off) = ticks;
  }
  return;
}


