/* 00425ddc module_mon_get_mark_timestamp_cb (was FUN_00425ddc) */
#define k_mark_ts_cmd 0x33
void module_mon_get_mark_timestamp_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425ddc");
void module_mon_get_mark_timestamp_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: param_1 is an unused event context; event_msg carries the mark-timestamp reply header. */
  /* wave 2: stack buffers and split packet fields renamed. */
  undefined1 sendcfg_ctx [24];
  undefined1 mark_ts_buf [24];
  
  sysparam_get_mark_timestamp(mark_ts_buf);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_mark_ts_cmd,mark_ts_buf,0x15);
  return;
}


