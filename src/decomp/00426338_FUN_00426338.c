/* 00426338 mon_forward_cmd_0x2f_cb (was FUN_00426338) */
void mon_forward_cmd_0x2f_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00426338");
void mon_forward_cmd_0x2f_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg is forwarded on cmd 0x2f. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  
  if (*(char *)(event_msg + 8) != -0x80) {
    protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
    protocol_sendcfg_version(sendcfg_ctx,1);
    protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
    protocol_send(sendcfg_ctx,0x2f,event_msg + 0xf,
                  (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  }
  return;
}


