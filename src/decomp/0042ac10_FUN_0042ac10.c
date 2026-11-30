/* 0042ac10 server_test_cmd_0x101_cb (was FUN_0042ac10) */
#define k_server_test_cmd 0x101
void server_test_cmd_0x101_cb(undefined4 unused,int pkt) __asm__("FUN_0042ac10");
void server_test_cmd_0x101_cb(undefined4 unused,int pkt)

{
  undefined1 cfg [24];
  
  protocol_sendcfg_receiver
            (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
             *(byte *)(pkt + 9) & 0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,5,1000,1,0);
  protocol_sendcfg_hook(cfg,ServerTestDownlinkRetryHook);
  protocol_sendcfg_ack_callback(cfg,ServerTestDownlinkRetryAckCallBack);
  protocol_send(cfg,k_server_test_cmd,pkt + 0xf,
                (uint)*(byte *)(pkt + 2) | (*(byte *)(pkt + 1) & 0xf) << 8);
  return;
}


