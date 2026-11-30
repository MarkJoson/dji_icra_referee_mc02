/* 004438dc stimer_creat */

#define k_stimer_node_size 0x28 /* timer node bytes */
#define k_stimer_active_off 0x11 /* active-flag byte offset */

undefined4 *
stimer_creat(undefined4 name,uint period_ms,undefined1 reload,undefined4 timer_id,
            undefined4 callback)

{
  uint tick_ms;
  undefined4 *timer;
  int work;
  
  /* Allocate a timer (name/id/reload/callback), convert the period to ticks, and link it active. */
  timer = (undefined4 *)heap_malloc(k_stimer_node_size);
  if (timer == (undefined4 *)0x0) {
    timer = (undefined4 *)0x0;
  }
  else {
    if (g_stimer_thread_inited == 0) {
      g_stimer_thread_inited = 1;
      work = dbgv("pcreate",(unsigned)(stimer_thread)), pthread_create((pthread_t *)&g_stimer_thread,(pthread_attr_t *)0x0,stimer_thread,
                             (void *)0x0);
      if (work != 0) {
        return (undefined4 *)0x0;
      }
    }
    tick_ms = g_stimer_tick_ms;
    timer[2] = name;
    if (tick_ms == 0) {
      trap(0x1c00);
    }
    *(undefined1 *)((int)timer + k_stimer_active_off) = 1;
    timer[3] = timer_id;
    *(undefined1 *)(timer + 4) = reload;
    timer[9] = callback;
    work = period_ms / tick_ms + (uint)(period_ms % tick_ms != 0);
    timer[6] = work;
    timer[5] = work;
    pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
    *(undefined4 **)(p_stimer_active_list + 4) = timer;
    *timer = p_stimer_active_list;
    timer[1] = &p_stimer_active_list;
    p_stimer_active_list = (undefined *)timer;
    pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
  }
  return timer;
}


