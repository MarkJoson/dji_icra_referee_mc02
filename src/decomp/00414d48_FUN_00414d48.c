/* 00414d48 speed_mon_data_forward_handle (was FUN_00414d48) */
/* file-local speed-monitor constants */
#define k_slot_index_mask 0x1f /* payload slot index mask */
#define k_speed_slot_count 3 /* tracked speed-monitor slots */
#define k_speed_history_stride 0x6c /* bytes per slot in g_speed_mon_sample_history */
#define k_speed_history_word_stride 0x36 /* 16-bit words per slot */
#define k_speed_history_samples 0x32 /* samples stored per slot */
#define k_speed_history_bytes 100 /* byte span of the stored sample list */
#define k_speed_history_last 0x31 /* last valid sample index */
#define k_speed_payload_len 0x1e /* forwarded 0x26 payload bytes */
#define k_cmd_speed_mon_0x26 0x26 /* server command id for speed-mon data */
#define k_speed_report_interval_ms 500 /* sendcfg attribute interval */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */

void speed_mon_data_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp) __asm__("FUN_00414d48");
void speed_mon_data_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp)

{
  longlong timestamp_us64;
  undefined4 float_word;
  uint scratch_u32;
  int hist_offset;
  char *p_speed_history;
  int history_entry_index;
  uint timestamp_low;
  char *p_sample;
  unsigned char __pad16[16]; unsigned char __frame[65322];
#define speed_pkt_slot (*( byte * )( __frame + 0 ))
#define speed_pkt_sample_no (*( undefined1 * )( __frame + 1 ))
#define speed_pkt_speed (*( undefined4 * )( __frame + 2 ))
#define speed_pkt_field14 (*( undefined4 * )( __frame + 6 ))
#define speed_pkt_field18 (*( undefined4 * )( __frame + 10 ))
#define speed_pkt_field1c (*( undefined4 * )( __frame + 14 ))
#define speed_pkt_field20 (*( undefined4 * )( __frame + 18 ))
#define speed_ts_sec_be (*( uint * )( __frame + 22 ))
#define speed_ts_usec_be (*( uint * )( __frame + 26 ))

  scratch_u32 = *(byte *)(payload + 9) & k_slot_index_mask;
  if (scratch_u32 < k_speed_slot_count) {
    p_speed_history = &g_speed_mon_sample_history + scratch_u32 * k_speed_history_stride;
    if (*p_speed_history == '\0') {
      *p_speed_history = '\x01';
      hist_offset = 0;
      do {
        history_entry_index = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_word_stride + hist_offset;
        hist_offset = hist_offset + 1;
        *(undefined2 *)(&g_speed_mon_sample_history + (history_entry_index + 4) * 2) = *(undefined2 *)(payload + 10);
      } while (hist_offset != k_speed_history_samples);
    }
    else {
      hist_offset = 0;
      p_sample = p_speed_history;
      do {
        hist_offset = hist_offset + 2;
        if (*(short_u *)(p_sample + 8) == *(short_u *)(payload + 10)) {
          return;
        }
        p_sample = p_speed_history + hist_offset;
      } while (hist_offset != k_speed_history_bytes);
      *(short_u *)(&g_speed_mon_sample_history + (scratch_u32 * k_speed_history_word_stride + *(int_u *)(&g_speed_mon_sample_history_index + scratch_u32 * k_speed_history_stride) + 4) * 2) =
           *(short_u *)(payload + 10);
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_stride;
      *(int_u *)(&g_speed_mon_sample_history_index + hist_offset) = *(int_u *)(&g_speed_mon_sample_history_index + hist_offset) + 1;
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_speed_history_stride;
      if (k_speed_history_last < *(uint *)(&g_speed_mon_sample_history_index + hist_offset)) {
        *(undefined4 *)(&g_speed_mon_sample_history_index + hist_offset) = 0;
      }
    }
  }
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x10));
  *(undefined4 *)(payload + 0x10) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x14));
  *(undefined4 *)(payload + 0x14) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x18));
  *(undefined4 *)(payload + 0x18) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x1c));
  *(undefined4 *)(payload + 0x1c) = float_word;
  speed_pkt_field20 = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x20));
  *(undefined4 *)(payload + 0x20) = speed_pkt_field20;
  speed_pkt_speed = *(undefined4 *)(payload + 0x10);
  speed_pkt_slot = *(byte *)(payload + 9) & k_slot_index_mask;
  speed_pkt_sample_no = *(undefined1 *)(payload + 0xf);
  speed_pkt_field14 = *(undefined4 *)(payload + 0x14);
  speed_pkt_field18 = *(undefined4 *)(payload + 0x18);
  speed_pkt_field1c = *(undefined4 *)(payload + 0x1c);
  if (timestamp == (int_u *)0x0) {
    speed_ts_usec_be = 0;
    speed_ts_sec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    timestamp_low = (uint)timestamp_us64;
    scratch_u32 = (uint)((ulonglong)timestamp_us64 >> 0x20);
    speed_ts_sec_be = timestamp_low * 0x1000000 | timestamp_low >> 0x18 | (timestamp_low & 0xff0000) >> 8 | (timestamp_low & 0xff00) << 8;
    speed_ts_usec_be = scratch_u32 * 0x1000000 | scratch_u32 >> 0x18 | (scratch_u32 & 0xff0000) >> 8 | (scratch_u32 & 0xff00) << 8;
  }
  speed_pkt_speed = HOST_ENDIAN_FLOAT();
  speed_pkt_field14 = HOST_ENDIAN_FLOAT(speed_pkt_field14);
  speed_pkt_field18 = HOST_ENDIAN_FLOAT(speed_pkt_field18);
  speed_pkt_field1c = HOST_ENDIAN_FLOAT(speed_pkt_field1c);
  speed_pkt_field20 = HOST_ENDIAN_FLOAT(speed_pkt_field20);
  protocol_send_server(2,k_speed_report_interval_ms,1,0,k_cmd_speed_mon_0x26,&speed_pkt_slot,k_speed_payload_len);
  return;
}


