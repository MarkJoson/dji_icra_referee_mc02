/* 0043aa90 protocol_link_test_start */
/* Renamed: param_1 -> robot_addr, param_2 -> send_count, param_3 -> period, param_4 -> timeout, param_5 -> resend_limit, puVar1 -> prev_tail, __s -> link_test, local_res0 -> target_id */

undefined4 *
protocol_link_test_start
          (undefined4 robot_addr,uint send_count,undefined4 period,undefined4 timeout,byte resend_limit)

{
  undefined *prev_tail;
  undefined4 *link_test;
  undefined2 target_id;
  
  pthread_mutex_init((pthread_mutex_t *)debug_mutex,(pthread_mutexattr_t *)0x0);
  link_test = (undefined4 *)protocol_port_zalloc(0x50);
  if (link_test == (undefined4 *)0x0) {
    link_test = (undefined4 *)0x0;
  }
  else {
    memset(link_test,0,0x50);
    target_id = (undefined2)((uint)robot_addr >> 0x10);
    *(undefined2 *)(link_test + 3) = target_id;
    *(byte *)(link_test + 7) = resend_limit;
    link_test[2] = g_protocol_link_test_id;
    link_test[6] = send_count;
    link_test[4] = period;
    link_test[5] = timeout;
    g_protocol_link_test_id = g_protocol_link_test_id + 1;
    link_test[0x12] = link_test + 0x12;
    link_test[0x13] = link_test + 0x12;
    if (5 < resend_limit) {
      *(undefined1 *)(link_test + 7) = 5;
    }
    if (0x100 < send_count) {
      link_test[6] = 0x100;
    }
    pthread_mutex_lock((pthread_mutex_t *)debug_mutex);
    prev_tail = p_protocol_link_test_list_tail;
    p_protocol_link_test_list_tail = (undefined *)link_test;
    *link_test = &p_protocol_link_test_list;
    link_test[1] = prev_tail;
    *(undefined4 **)prev_tail = link_test;
    pthread_mutex_unlock((pthread_mutex_t *)debug_mutex);
  }
  return link_test;
}


