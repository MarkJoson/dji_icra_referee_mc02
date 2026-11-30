/* 0042bae4 ui_time_sync_cb (was FUN_0042bae4) */
/* WARNING: Removing unreachable block (ram,0x0042bb38) */

void ui_time_sync_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042bae4");
void ui_time_sync_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: ntp_* hold the NTP timestamp written back on cmd 0x1801. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint ntp_hi;
  uint ntp_lo;
  ulonglong ntp_ts_min;
  undefined8 ntp_ts;
  undefined1 sendcfg_ctx [24];
  
  if ((ushort)(*(ushort *)(event_msg + 0xf) >> 8 | *(ushort *)(event_msg + 0xf) << 8) == 1) {
    ntp_ts_min = ntp_timestamp_ms();
    if (ntp_ts_min < 0xd5119ee8c9) {
      *(undefined4 *)(event_msg + 0x18) = 0;
      *(undefined4 *)(event_msg + 0x14) = 0;
    }
    else {
      ntp_ts = ntp_timestamp_ms();
      ntp_hi = (uint)((ulonglong)ntp_ts >> 0x20);
      ntp_lo = (uint)ntp_ts;
      *(uint *)(event_msg + 0x18) =
           ntp_hi << 0x18 | ntp_hi >> 0x18 | (ntp_hi & 0xff0000) >> 8 | (ntp_hi & 0xff00) << 8;
      *(uint *)(event_msg + 0x14) =
           ntp_lo << 0x18 | ntp_lo >> 0x18 | (ntp_lo & 0xff0000) >> 8 | (ntp_lo & 0xff00) << 8;
    }
  }
  protocol_sendcfg_receiver(sendcfg_ctx,0xf,0,0);
  protocol_sendcfg_version(sendcfg_ctx,1);
  protocol_sendcfg_attr(sendcfg_ctx,1,0,0,0);
  protocol_send(sendcfg_ctx,0x1801,event_msg + 0xf,
                (uint)*(byte *)(event_msg + 2) | (*(byte *)(event_msg + 1) & 0xf) << 8);
  return;
}


