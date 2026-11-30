/* 0042b018 server_test_lost_report_cb (was FUN_0042b018) */
void server_test_lost_report_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b018");
void server_test_lost_report_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: seq_raw is the report sequence; p_seq_word scans the lost-sequence table. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint seq_raw;
  ushort *p_seq_word;
  ushort *p_next_seq_word;
  undefined1 sendcfg_ctx [28];
  
  seq_raw = *(uint *)(event_msg + 0xf);
  server_test_lost_range_add(g_link_test_last_seq,
               (seq_raw << 0x18 | seq_raw >> 0x18 | seq_raw >> 8 & 0xff00 | (seq_raw & 0xff00) << 8) - 1);
  g_link_test_last_seq = 0xffffffff;
  p_seq_word = &g_link_test_lost_seq_tab;
  do {
    p_next_seq_word = p_seq_word + 1;
    *p_seq_word = *p_seq_word >> 8 | *p_seq_word << 8;
    p_seq_word = p_next_seq_word;
  } while (p_next_seq_word != (ushort *)&g_link_test_thread);
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x94,&g_link_test_result_buf,0x1ef);
  memset(&g_link_test_result_buf,0,0x180);
  return;
}


