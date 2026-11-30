/* 0042af94 server_test_lost_range_add (was FUN_0042af94) */
void server_test_lost_range_add(int first_lost,int last_lost) __asm__("FUN_0042af94");
void server_test_lost_range_add(int first_lost,int last_lost)

{
  short seq_short;
  int i;
  int lost_span;
  uint lost_cnt;
  
  lost_span = (last_lost - first_lost) + -1;
  if (lost_span < 1) {
    if (lost_span < -1) {
      g_link_test_lost_cnt = g_link_test_lost_cnt - 1;
      return;
    }
  }
  else {
    i = 0;
    lost_cnt = (uint)g_link_test_lost_cnt;
    do {
      seq_short = (short)i;
      i = i + 1;
      *(short_u *)(&g_link_test_result_hdr + ((lost_cnt & 0xff) + 4) * 2) = seq_short + (short)first_lost + 1;
      lost_cnt = (uint)g_link_test_lost_cnt + i;
    } while (i < lost_span);
    g_link_test_lost_cnt = ((char)(last_lost - first_lost) + g_link_test_lost_cnt) - 1;
  }
  return;
}


