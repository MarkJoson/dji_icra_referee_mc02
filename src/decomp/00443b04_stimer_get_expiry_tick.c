/* 00443b04 stimer_get_expiry_tick */

#define k_stimer_expiry_off 0x18 /* expiry-in-ticks field offset */

undefined4 stimer_get_expiry_tick(int timer)

{
  if (timer == 0) {
    return 0;
  }
  return *(undefined4 *)(timer + k_stimer_expiry_off);
}


