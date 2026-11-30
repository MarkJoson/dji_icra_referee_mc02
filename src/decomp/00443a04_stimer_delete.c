/* 00443a04 stimer_delete */

void stimer_delete(int_u *timer)

{
  int_u *p_prev;
  int next_node;
  
  if (timer == (int_u *)0x0) {
    return;
  }
  pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
  p_prev = (int_u *)timer[1];
  next_node = *timer;
  *(int_u **)(next_node + 4) = p_prev;
  *p_prev = next_node;
  pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  heap_free(timer);
  return;
}


