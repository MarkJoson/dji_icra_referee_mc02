extern void dbgv(const char*,unsigned);
/* 0042b274 FUN_0042b274 */

void test_thread(void) __asm__("FUN_0042b274");
void test_thread(void)

{
  /* wave 2: p_list_node/p_sort_node walk and sort the module linked list; double_val_a/b average the stats. */
  /* wave 2: stack buffers and split packet fields renamed. */
  bool status_tick_expired;
  undefined **p_sort_node;
  uint interval_max_candidate;
  undefined4 *p_link_tmp;
  undefined **p_sort_prev;
  uint interval_val;
  undefined *p_prev_node;
  undefined *p_node_next;
  undefined **p_walk_node;
  uint delay_max_candidate;
  uint tick_or_delay;
  undefined **p_list_node;
  undefined **p_list_next;
  undefined **p_list_end;
  undefined8 double_val_a;
  undefined8 double_val_b;
  undefined4 dword_scratch;
  undefined4 interval_cfg;
  undefined4 payload_len_cfg;
  undefined1 sendcfg_ctx [24];
  undefined1 evt_subscriber [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define delay_avg_hi (*( undefined4 * )( __frame + 0 ))
#define delay_avg_lo (*( undefined4 * )( __frame + 4 ))

  undefined *recv_cnt_ptr;
  
  signal(1,server_test_signal_exit_cb);
  signal(2,server_test_signal_exit_cb);
  signal(3,server_test_signal_exit_cb);
  p_link_test_module_list_tail = (undefined *)&p_link_test_module_list;
  p_link_test_module_list = (undefined *)&p_link_test_module_list;
  sleep(2);
  event_subscriber_init(evt_subscriber,0);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x91);
  event_subscribe(evt_subscriber,0x91,0x200,0x20,server_test_rx_stats_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x92);
  event_subscribe(evt_subscriber,0x92,0x200,0x10,server_test_lost_report_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x99);
  event_subscribe(evt_subscriber,0x99,0x200,0x10,server_test_config_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x100);
  event_subscribe(evt_subscriber,0x100,0x200,0x200,server_test_stats_record_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x101);
  event_subscribe(evt_subscriber,0x101,0x1f,0x20,server_test_cmd_0x101_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x102);
  event_subscribe(evt_subscriber,0x102,0x15,0x10,server_test_cmd_0x102_cb);
  dbgv("ca0",(unsigned)evt_subscriber); dbgv("ca1",0x1414);
  event_subscribe(evt_subscriber,0x1414,0x3d,0x10,server_test_cmd_0x1414_cb);
  memset(&g_link_test_report_pkt,0,0x21c);
  tick_or_delay = 0;
  do {
    tick_or_delay = tick_or_delay + 1;
    protocol_debug_process();
    event_msg_process(evt_subscriber);
    if (g_link_test_report_interval_ms <= tick_or_delay) {
      if (-1 < g_link_test_countdown_ms) {
        if (g_link_test_countdown_ms == 0) {
          status_tick_expired = 500 < g_link_test_status_tick;
          g_link_test_status_tick = g_link_test_status_tick + 1;
          if (status_tick_expired) {
            g_link_test_status_tick = 0;
            g_link_test_countdown_ms = -1;
            p_list_node = (undefined **)p_link_test_module_list;
            p_list_next = *(undefined ***)p_link_test_module_list;
            while (p_list_end = p_list_node + 2, p_list_node != &p_link_test_module_list) {
              if (p_list_end != (undefined **)0x0) {
                if (((undefined **)p_list_node[2] != p_list_end) &&
                   (p_walk_node = p_list_end, *(undefined ***)p_list_node[2] != p_list_end)) {
                  while (p_sort_node = (undefined **)p_list_node[2], p_walk_node != *(undefined ***)p_list_node[2]
                        ) {
                    while (p_sort_prev = (undefined **)*p_sort_node, p_sort_prev != p_walk_node) {
                      if (*(ushort *)(p_sort_prev + 2) < *(ushort *)(p_sort_node + 2)) {
                        p_link_tmp = (undefined4 *)p_sort_node[1];
                        p_node_next = *p_sort_prev;
                        *p_link_tmp = p_sort_prev;
                        p_sort_prev[1] = (undefined *)p_link_tmp;
                        *p_sort_prev = (undefined *)p_sort_node;
                        p_sort_node[1] = (undefined *)p_sort_prev;
                        *p_sort_node = p_node_next;
                        *(undefined ***)(p_node_next + 4) = p_sort_node;
                      }
                      else {
                        p_sort_node = p_sort_prev;
                      }
                    }
                    p_walk_node = p_sort_node;
                  }
                }
                g_link_test_cur_type = *(undefined1 *)(p_list_node + 4);
                tick_or_delay = (uint)p_list_node[4] >> 0x10 & 0x1f;
                g_link_test_cur_id = (byte)tick_or_delay | (byte)((uint)p_list_node[4] >> 0x10) & 0xe0;
                g_link_test_delay_sum_hi = 0;
                g_link_test_delay_sum_lo = 0;
                g_link_test_delay_min = 0xffffffff;
                g_link_test_interval_min = 0xffffffff;
                g_link_test_recv_cnt = p_list_node[5];
                g_link_test_delay_max = 0;
                g_link_test_interval_sum = 0;
                g_link_test_interval_max = 0;
                g_link_test_last_recv_seq = 0;
                dword_scratch = g_link_test_report_cnt;
                p_node_next = g_link_test_recv_cnt;
                interval_cfg = g_link_test_interval_ms;
                payload_len_cfg = g_link_test_payload_len_cfg;
                debug_log(4,
                          "@@ ====================================result:type:%d id:%d send:%d recv:%d interval:%d lenght %d\r\n"
                          ,g_link_test_cur_type,tick_or_delay,g_link_test_report_cnt,g_link_test_recv_cnt,g_link_test_interval_ms,g_link_test_payload_len_cfg);
                p_walk_node = (undefined **)p_list_node[2];
                p_sort_node = *(undefined ***)p_list_node[2];
                while (p_walk_node != p_list_end) {
                  if (p_walk_node != (undefined **)0x0) {
                    tick_or_delay = (uint)*(ushort *)((int)p_walk_node + 10);
                    g_link_test_delay_sum_lo = tick_or_delay + g_link_test_delay_sum_lo;
                    g_link_test_delay_sum_hi = (uint)(g_link_test_delay_sum_lo < tick_or_delay) + g_link_test_delay_sum_hi;
                    interval_val = (uint)*(ushort *)(p_walk_node + 3);
                    g_link_test_interval_sum = interval_val + g_link_test_interval_sum;
                    delay_max_candidate = tick_or_delay;
                    if (tick_or_delay < g_link_test_delay_max) {
                      delay_max_candidate = g_link_test_delay_max;
                    }
                    if (g_link_test_delay_min < tick_or_delay) {
                      tick_or_delay = g_link_test_delay_min;
                    }
                    interval_max_candidate = interval_val;
                    if (interval_val < g_link_test_interval_max) {
                      interval_max_candidate = g_link_test_interval_max;
                    }
                    if (g_link_test_interval_min < interval_val) {
                      interval_val = g_link_test_interval_min;
                    }
                    g_link_test_delay_max = delay_max_candidate;
                    g_link_test_delay_min = tick_or_delay;
                    g_link_test_interval_max = interval_max_candidate;
                    g_link_test_interval_min = interval_val;
                    if (1 < *(ushort *)(p_walk_node + 2) - g_link_test_last_recv_seq) {
                      debug_log(4,"@@ lost %d ~ %d \r\n",g_link_test_last_recv_seq,(uint)*(ushort *)(p_walk_node + 2)
                                ,dword_scratch,p_node_next,interval_cfg,payload_len_cfg);
                    }
                    g_link_test_last_recv_seq = (uint)*(ushort *)(p_walk_node + 2);
                    p_prev_node = *p_walk_node;
                    p_link_tmp = (undefined4 *)p_walk_node[1];
                    *(undefined4 **)(p_prev_node + 4) = p_link_tmp;
                    *p_link_tmp = p_prev_node;
                    heap_free(p_walk_node);
                  }
                  p_walk_node = p_sort_node;
                  p_sort_node = (undefined **)*p_sort_node;
                }
                p_link_tmp = (undefined4 *)p_list_node[1];
                p_node_next = *p_list_node;
                *(undefined4 **)(p_node_next + 4) = p_link_tmp;
                *p_link_tmp = p_node_next;
                heap_free(p_list_node);
                recv_cnt_ptr = g_link_test_recv_cnt;
                double_val_a = __floatunsidf(g_link_test_recv_cnt);
                dword_scratch = (undefined4)((ulonglong)double_val_a >> 0x20);
                double_val_b = __floatundidf(g_link_test_delay_sum_hi,g_link_test_delay_sum_lo);
                double_val_b = __divdf3((int)((ulonglong)double_val_b >> 0x20),(int)double_val_b,dword_scratch,(int)double_val_a);
                g_link_test_delay_avg_hi = (undefined4)((ulonglong)double_val_b >> 0x20);
                g_link_test_delay_avg_lo = (undefined4)double_val_b;
                delay_avg_hi = g_link_test_delay_avg_hi;
                delay_avg_lo = g_link_test_delay_avg_lo;
                double_val_b = __floatunsidf(g_link_test_interval_sum);
                double_val_a = __divdf3((int)((ulonglong)double_val_b >> 0x20),(int)double_val_b,dword_scratch,(int)double_val_a);
                g_link_test_interval_avg_hi = (undefined4)((ulonglong)double_val_a >> 0x20);
                g_link_test_interval_avg_lo = (undefined4)double_val_a;
                debug_log(4,
                          "@@ [MC] lost:%5d  delay:%5.2f max:%5d min:%5d \n[POWER]lost:%5d  delay:%5.2f max:%5d min:%5d\r\n"
                         );
              }
              p_list_node = p_list_next;
              p_list_next = (undefined **)*p_list_next;
            }
          }
        }
        else {
          g_link_test_report_hdr = (ushort)g_link_test_send_len._2_1_ | (ushort)(g_link_test_send_len << 8);
          double_val_a = get_systemtime_64ms(1);
          g_link_test_report_time_hi = (undefined4)((ulonglong)double_val_a >> 0x20);
          g_link_test_report_time_lo = (undefined4)double_val_a;
          g_link_test_report_pad0 = 0;
          g_link_test_report_pad1 = 0;
          g_link_test_report_flag_a = 0xff;
          g_link_test_report_flag_b = 0xff;
          g_link_test_report_flag_c = 0x1f;
          g_link_test_report_zero_a = 0;
          g_link_test_report_zero_b = 0;
          g_link_test_report_zero_c = 0;
          protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
          protocol_send_v0(sendcfg_ctx,0x100,&g_link_test_report_pkt,g_link_test_send_len + 0x1c);
          g_link_test_report_pkt = g_link_test_report_pkt + 1;
          g_link_test_countdown_ms = g_link_test_countdown_ms + -1;
        }
      }
      tick_or_delay = 0;
    }
    sleepms(1);
  } while( true );
}


