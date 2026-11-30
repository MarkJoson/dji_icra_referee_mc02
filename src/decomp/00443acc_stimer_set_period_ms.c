/* 00443acc stimer_set_period_ms */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

void stimer_set_period_ms(int timer,uint period_ms)

{
  if (timer != 0) {
    if (g_stimer_tick_ms == 0) {
      trap(0x1c00);
    }
    *(uint *)(timer + k_stimer_period_off) = period_ms / g_stimer_tick_ms + (uint)(period_ms % g_stimer_tick_ms != 0);
  }
  return;
}


