/* 00443a88 stimer_get_period_ms */

#define k_stimer_period_off 0x14 /* period-in-ticks field offset */

int stimer_get_period_ms(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return g_stimer_tick_ms * *(int_u *)(timer + k_stimer_period_off);
}


