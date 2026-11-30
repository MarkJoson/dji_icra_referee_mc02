/* 00426008 module_mon_set_wifi_mac_cb (was FUN_00426008) */
#define k_wifi_mac_set_cmd 0x1401
void module_mon_set_wifi_mac_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426008");
void module_mon_set_wifi_mac_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: set_result is the 1-byte wifi MAC apply status sent on cmd 0x1401. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int set_ret;
  undefined1 sendcfg_ctx [24];
  char mac_str [20];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define set_result (*( undefined1 (*)[4] )( __frame + 0 ))
  set_result[0] = 0;
  sprintf(mac_str,"%02x:%02x:%02x:%02x:%02x:%02x",(uint)*(byte *)(event_msg + 0xf),
          (uint)*(byte *)(event_msg + 0x10),(uint)*(byte *)(event_msg + 0x11),
          (uint)*(byte *)(event_msg + 0x12),(uint)*(byte *)(event_msg + 0x13),
          (uint)*(byte *)(event_msg + 0x14));
  wifi_set_mac(mac_str,0);
  set_ret = wifi_set_mac(mac_str,1);
  if (set_ret != 0) {
    set_result[0] = 1;
  }
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_wifi_mac_set_cmd,set_result,1);
  return;
}


