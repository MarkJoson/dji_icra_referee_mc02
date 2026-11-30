/* 00443c3c stimer_start */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_start(undefined4 *timer)

{
  /* Link an inactive timer into the active list under g_stimer_mutex. */
  if ((timer == (undefined4 *)0x0) || (*(char *)((int)timer + k_stimer_active_off) != '\0')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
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


