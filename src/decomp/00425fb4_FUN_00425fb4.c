/* 00425fb4 module_mon_get_wifi_mac_cb (was FUN_00425fb4) */
#define k_wifi_mac_get_cmd 0x1404
void module_mon_get_wifi_mac_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425fb4");
void module_mon_get_wifi_mac_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the reply header. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  undefined1 mac_buf [8];
  
  wifi_get_mac(mac_buf);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_wifi_mac_get_cmd,mac_buf,6);
  return;
}


