/* 0042b98c ui_cmd_0x1800_cb (was FUN_0042b98c) */
void ui_cmd_0x1800_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042b98c");
void ui_cmd_0x1800_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: port_val is the byte-swapped port checked by ui_port_is_valid. */
  /* wave 2: stack buffers and split packet fields renamed. */
  int port_ok;
  ushort port_val;
  undefined1 sendcfg_ctx [24];
  
  if ((ushort)(*(ushort *)(event_msg + 0xf) >> 8 | *(ushort *)(event_msg + 0xf) << 8) == 0x301) {
    port_ok = ui_port_is_valid(*(ushort *)(event_msg + 0x13) >> 8 | *(ushort *)(event_msg + 0x13) << 8);
    if (port_ok == 0) {
      return;
    }
    port_ok = ui_port_is_valid(*(ushort *)(event_msg + 0x15) >> 8 | *(ushort *)(event_msg + 0x15) << 8);
    if (port_ok == 0) {
      return;
    }
    port_val = *(ushort *)(event_msg + 0x11) >> 8 | *(ushort *)(event_msg + 0x11) << 8;
    if (0x2ff < port_val) {
      return;
    }
    if (port_val < 0x200) {
      if (port_val < 0x105) {
        if (port_val < 0x100) {
          return;
        }
      }
      else if (port_val != 0x110) {
        return;
      }
    }
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0x80,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x29,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}


