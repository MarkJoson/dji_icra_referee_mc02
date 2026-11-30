/* 0042b114 server_test_rx_stats_cb (was FUN_0042b114) */
void server_test_rx_stats_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b114");
void server_test_rx_stats_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: cmp_flag marks a backwards sequence; field_val holds payload words. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint cmp_flag;
  uint prev_seq;
  uint timestamp_be;
  uint field_val;
  undefined1 sendcfg_ctx [28];
  
  prev_seq = g_link_test_last_seq;
  cmp_flag = *(uint *)(event_msg + 0xf);
  field_val = cmp_flag << 0x18 | cmp_flag >> 0x18 | cmp_flag >> 8 & 0xff00 | (cmp_flag & 0xff00) << 8;
  server_test_lost_range_add(g_link_test_last_seq,field_val);
  cmp_flag = (uint)((int)field_val < (int)prev_seq);
  g_link_test_last_seq = field_val;
  if (cmp_flag != 0) {
    g_link_test_last_seq = prev_seq;
  }
  field_val = *(uint *)(event_msg + 0x13);
  prev_seq = event_msg + 0x17U & 3;
  timestamp_be = field_val << 0x18 | field_val >> 0x18 | (field_val & 0xff0000) >> 8 | (field_val & 0xff00) << 8;
  field_val = event_msg + 0x1aU & 3;
  prev_seq = (*(int_u *)((event_msg + 0x17U) - prev_seq) << prev_seq * 8 | cmp_flag & 0xffffffffU >> (4 - prev_seq) * 8
          ) & -1 << (field_val + 1) * 8 | *(uint *)((event_msg + 0x1aU) - field_val) >> (3 - field_val) * 8;
  g_link_test_last_delay = timestamp_be - g_link_test_last_timestamp;
  g_link_test_last_data = prev_seq << 0x18 | prev_seq >> 0x18 | (prev_seq & 0xff0000) >> 8 | (prev_seq & 0xff00) << 8;
  g_link_test_last_timestamp = timestamp_be;
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x93,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}


