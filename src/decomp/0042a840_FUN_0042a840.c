/* 0042a840 server_test_cmd_0x102_cb (was FUN_0042a840) */
#define k_server_test_cmd 0x102
void server_test_cmd_0x102_cb(undefined4 unused,int pkt) __asm__("FUN_0042a840");
void server_test_cmd_0x102_cb(undefined4 unused,int pkt)

{
  undefined1 cfg [24];
  
  protocol_sendcfg_receiver
            (cfg,*(undefined1 *)(pkt + 8),*(byte *)(pkt + 9) >> 5,
             *(byte *)(pkt + 9) & 0x1f);
  protocol_sendcfg_version(cfg,1);
  protocol_sendcfg_attr(cfg,2,500,1,0);
  protocol_send(cfg,k_server_test_cmd,pkt + 0xf,
                (uint)*(byte *)(pkt + 2) | (*(byte *)(pkt + 1) & 0xf) << 8);
  return;
}


