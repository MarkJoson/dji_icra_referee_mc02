#define CBK(v) ((uint)(v) - 0x400000u < (uint)&__gold_rodata - 0x400000u)
/* 004437a0 FUN_004437a0 */

void stimer_thread(void) __asm__("FUN_004437a0");
void stimer_thread(void)

{
  undefined **p_exp_link;
  undefined **p_node;
  undefined **p_next;
  undefined *count_left;
  undefined4 *p_prev;
  
  /* Timer thread: expire active timers, then run callbacks from the expired list. */
  do {
    pthread_mutex_lock((pthread_mutex_t *)&g_stimer_mutex);
    p_node = (undefined **)p_stimer_active_list;
    p_next = *(undefined ***)p_stimer_active_list;
    while (p_node != &p_stimer_active_list) {
      count_left = (undefined *)0x0;
      if (p_node[6] != (undefined *)0x0) {
        p_node[6] = p_node[6] + -1;
        count_left = p_node[6];
      }
      if (count_left == (undefined *)0x0) {
        *(undefined ***)(p_stimer_expired_list + 4) = p_node + 7;
        p_exp_link = p_node + 7;
        p_node[7] = p_stimer_expired_list;
        p_stimer_expired_list = (undefined *)p_exp_link;
        p_node[8] = (undefined *)&p_stimer_expired_list;
        if (*(char *)(p_node + 4) == '\0') {
          p_prev = (undefined4 *)p_node[1];
          *(undefined1 *)((int)p_node + 0x11) = 0;
          count_left = *p_node;
          *(undefined4 **)(count_left + 4) = p_prev;
          *p_prev = count_left;
        }
        else {
          p_node[6] = p_node[5];
        }
      }
      p_node = p_next;
      p_next = (undefined **)*p_next;
    }
    pthread_mutex_unlock((pthread_mutex_t *)&g_stimer_mutex);
    p_node = (undefined **)p_stimer_expired_list;
    p_next = *(undefined ***)p_stimer_expired_list;
    while (p_node != &p_stimer_expired_list) {
      if (CBK(p_node[2])) {
        (*(code *)p_node[2])(p_node + -7);
      }
      p_prev = (undefined4 *)p_node[1];
      count_left = *p_node;
      *(undefined4 **)(count_left + 4) = p_prev;
      *p_prev = count_left;
      p_node = p_next;
      p_next = (undefined **)*p_next;
    }
    usleep(g_stimer_thread_sleep_us);
  } while( true );
}


