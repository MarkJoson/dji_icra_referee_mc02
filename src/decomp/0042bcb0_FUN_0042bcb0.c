/* 0042bcb0 ui_event_notify_cb (was FUN_0042bcb0) */
void ui_event_notify_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bcb0");
void ui_event_notify_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: event_class selects the warning code sent in notify_pkt on cmd 0x206. */
  uint event_class;
  unsigned char __pad16[16]; unsigned char __frame[20];
#define notify_pkt (*( byte (*)[12] )( __frame + 0 ))
  event_class = *(byte *)(event_msg + 0x17) & 3;
  if (event_class - 1 < 2) {
    notify_pkt[0] = 0;
  }
  else {
    if (event_class != 3) {
      return;
    }
    notify_pkt[0] = 0x50;
  }
  notify_pkt[0] = notify_pkt[0] | *(byte *)(event_msg + 9) & 0xf;
  ui_send_msg_0x1801(0x206,notify_pkt,1);
  return;
}


