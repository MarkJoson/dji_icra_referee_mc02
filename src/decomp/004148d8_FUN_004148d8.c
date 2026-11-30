/* 004148d8 rfid_push_forward_handle (was FUN_004148d8) */
/* file-local RFID-push constants */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */
#define k_rfid_push_payload_len 0x10 /* RFID code + 8-byte timestamp */
#define k_cmd_rfid_push_0x27 0x27 /* server command id for RFID pushes */

void rfid_push_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int *timestamp) __asm__("FUN_004148d8");
void rfid_push_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int *timestamp)

{
  longlong timestamp_us64;
  void *rfid_buf;
  uint ts_high;
  uint ts_low;
  undefined1 rfid_code_buf [8];
  uint ts_usec_be;
  uint ts_sec_be;
  
  rfid_buf = memcpy(rfid_code_buf,(void *)(payload + 0xf),8);
  if (timestamp == (int *)0x0) {
    ts_sec_be = 0;
    ts_usec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    ts_low = (uint)timestamp_us64;
    ts_high = (uint)((ulonglong)timestamp_us64 >> 0x20);
    ts_usec_be = ts_low * 0x1000000 | ts_low >> 0x18 | (ts_low & 0xff0000) >> 8 | (ts_low & 0xff00) << 8;
    ts_sec_be = ts_high * 0x1000000 | ts_high >> 0x18 | (ts_high & 0xff0000) >> 8 | (ts_high & 0xff00) << 8;
  }
  protocol_send_server(1,0,0,0,k_cmd_rfid_push_0x27,rfid_buf,k_rfid_push_payload_len);
  return;
}


