/* 0042a728 server_test_config_cb (was FUN_0042a728) */
#define k_link_test_max_payload 0x200
void server_test_config_cb(undefined4 unused,int pkt) __asm__("FUN_0042a728");
void server_test_config_cb(undefined4 unused,int pkt)

{
  uint be32;
  
  memset(&g_link_test_report_pkt,0,0x21c);
  be32 = *(uint *)(pkt + 0x13);
  g_link_test_countdown_ms = be32 << 0x18 | be32 >> 0x18 | (be32 & 0xff0000) >> 8 | (be32 & 0xff00) << 8;
  be32 = *(uint *)(pkt + 0xf);
  g_link_test_report_interval_ms = be32 << 0x18 | be32 >> 0x18 | (be32 & 0xff0000) >> 8 | (be32 & 0xff00) << 8;
  g_link_test_send_len = (uint)(*(ushort *)(pkt + 0x17) >> 8) |
                 ((int)(short)*(ushort *)(pkt + 0x17) & 0xffU) << 8;
  g_link_test_payload_len_cfg = g_link_test_send_len;
  g_link_test_report_cnt = g_link_test_countdown_ms;
  g_link_test_interval_ms = g_link_test_report_interval_ms;
  if (k_link_test_max_payload < g_link_test_send_len) {
    g_link_test_send_len = k_link_test_max_payload;
  }
  g_link_test_idle_flag = 0;
  g_link_test_last_seq = 0xffffffff;
  return;
}


