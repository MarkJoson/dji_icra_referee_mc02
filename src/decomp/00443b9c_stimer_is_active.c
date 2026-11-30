/* 00443b9c stimer_is_active */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

undefined1 stimer_is_active(int timer)

{
  return *(undefined1 *)(timer + k_stimer_active_off);
}


