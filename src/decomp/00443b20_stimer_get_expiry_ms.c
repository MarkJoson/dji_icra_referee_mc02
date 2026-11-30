/* 00443b20 stimer_get_expiry_ms */

#define k_stimer_expiry_off 0x18 /* expiry-in-ticks field offset */

int stimer_get_expiry_ms(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return g_stimer_tick_ms * *(int_u *)(timer + k_stimer_expiry_off);
}


