/* 00443cd0 stimer_stop */

#define k_stimer_active_off 0x11 /* active-flag byte offset */

void stimer_stop(int_u *timer)

{
  int_u *p_prev;
  int next_node;
  
  /* Unlink an active timer from the list and clear its active flag. */
  if ((timer == (int_u *)0x0) || (*(char *)((int)timer + k_stimer_active_off) != '\x01')) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  if (*(char *)((int)timer + k_stimer_active_off) == '\x01') {
    p_prev = (int_u *)timer[1];
    next_node = *timer;
    *(undefined1 *)((int)timer + k_stimer_active_off) = 0;
    *(int_u **)(next_node + 4) = p_prev;
    *p_prev = next_node;
  }
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  return;
}


