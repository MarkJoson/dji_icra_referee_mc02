/* 00443ba8 stimer_reset */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_reset(undefined4 *timer)

{
  if (timer == (undefined4 *)0x0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  /* Reload the remaining ticks and re-link the timer if it was inactive. */
  timer[6] = timer[5];
  if (*(char *)((int)timer + k_stimer_active_off) == '\0') {
    *(undefined1 *)((int)timer + k_stimer_active_off) = 1;
    *(undefined4 **)(p_stimer_active_list + 4) = timer;
    *timer = p_stimer_active_list;
    timer[1] = &p_stimer_active_list;
    p_stimer_active_list = (undefined *)timer;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  return;
}


