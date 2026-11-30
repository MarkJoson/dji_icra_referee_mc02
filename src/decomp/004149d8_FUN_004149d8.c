/* 004149d8 armor_hit_forward_handle (was FUN_004149d8) */
/* file-local armor-hit constants */
#define k_slot_index_mask 0x1f /* payload slot index mask */
#define k_armor_history_stride 0x6c /* bytes per armor record in g_armor_hit_history */
#define k_armor_history_word_stride 0x36 /* 16-bit words per armor record */
#define k_armor_history_samples 0x32 /* samples stored per armor record */
#define k_armor_history_bytes 100 /* byte span of the stored sample list */
#define k_armor_history_last 0x31 /* last valid sample index */
#define k_armor_hit_payload_len 0x10 /* forwarded 0x25 payload bytes */
#define k_cmd_armor_hit_0x25 0x25 /* server command id for armor hits */
#define k_hit_report_interval_ms 500 /* sendcfg attribute interval */
#define k_armor_hit_light_ms 300 /* hit light-effect timer period */
#define k_light_bit_armor_hit_42 0x200000 /* 42mm hit light-effect bit */
#define k_light_bit_armor_hit_17 0x100000 /* 17mm hit light-effect bit */
#define k_usec_per_sec 1000000 /* microseconds per second for the timestamp conversion */

void armor_hit_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp) __asm__("FUN_004149d8");
void armor_hit_forward_handle(undefined4 event_id,int payload,undefined4 payload_len,int_u *timestamp)

{
  longlong timestamp_us64;
  undefined4 float_word;
  byte armor_type;
  uint scratch_u32;
  int hist_offset;
  char *p_armor_history;
  int history_entry_index;
  uint timestamp_low;
  char *p_sample;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define hit_pkt_word0 (*( uint * )( __frame + 0 ))
#define hit_pkt_word4 (*( undefined4 * )( __frame + 4 ))
#define hit_ts_sec_be (*( uint * )( __frame + 8 ))
#define hit_ts_usec_be (*( uint * )( __frame + 12 ))

  scratch_u32 = *(byte *)(payload + 9) & k_slot_index_mask;
  if (scratch_u32 < 10) {
    p_armor_history = &g_armor_hit_history + scratch_u32 * k_armor_history_stride;
    if (*p_armor_history == '\0') {
      *p_armor_history = '\x01';
      hist_offset = 0;
      do {
        history_entry_index = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_word_stride + hist_offset;
        hist_offset = hist_offset + 1;
        *(undefined2 *)(&g_armor_hit_history + (history_entry_index + 4) * 2) = *(undefined2 *)(payload + 10);
      } while (hist_offset != k_armor_history_samples);
    }
    else {
      hist_offset = 0;
      p_sample = p_armor_history;
      do {
        hist_offset = hist_offset + 2;
        if (*(short_u *)(p_sample + 8) == *(short_u *)(payload + 10)) {
          return;
        }
        p_sample = p_armor_history + hist_offset;
      } while (hist_offset != k_armor_history_bytes);
      *(short_u *)(&g_armor_hit_history + (scratch_u32 * k_armor_history_word_stride + *(int_u *)(&g_armor_hit_history_index + scratch_u32 * k_armor_history_stride) + 4) * 2) =
           *(short_u *)(payload + 10);
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_stride;
      *(int_u *)(&g_armor_hit_history_index + hist_offset) = *(int_u *)(&g_armor_hit_history_index + hist_offset) + 1;
      hist_offset = (*(byte *)(payload + 9) & k_slot_index_mask) * k_armor_history_stride;
      if (k_armor_history_last < *(uint *)(&g_armor_hit_history_index + hist_offset)) {
        *(undefined4 *)(&g_armor_hit_history_index + hist_offset) = 0;
      }
    }
  }
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0xf));
  *(undefined4 *)(payload + 0xf) = float_word;
  float_word = HOST_ENDIAN_FLOAT(*(undefined4 *)(payload + 0x13));
  *(undefined4 *)(payload + 0x13) = float_word;
  hit_pkt_word0 = CONCAT13(*(undefined1 *)(payload + 0x17),
                      (int3)CONCAT31(hit_pkt_word0._0_3_,*(undefined1 *)(payload + 9))) & 0x3ffff1f;
  scratch_u32 = __fixunssfsi(float_word);
  hit_pkt_word0 = hit_pkt_word0 & 0xff0000ff | (scratch_u32 & 0xffff) << 8;
  hit_pkt_word4 = *(undefined4 *)(payload + 0xf);
  if (timestamp == (int_u *)0x0) {
    hit_ts_usec_be = 0;
    hit_ts_sec_be = 0;
  }
  else {
    timestamp_us64 = (longlong)*timestamp * k_usec_per_sec + (longlong)timestamp[1];
    timestamp_low = (uint)timestamp_us64;
    scratch_u32 = (uint)((ulonglong)timestamp_us64 >> 0x20);
    hit_ts_sec_be = timestamp_low * 0x1000000 | timestamp_low >> 0x18 | (timestamp_low & 0xff0000) >> 8 | (timestamp_low & 0xff00) << 8;
    hit_ts_usec_be = scratch_u32 * 0x1000000 | scratch_u32 >> 0x18 | (scratch_u32 & 0xff0000) >> 8 | (scratch_u32 & 0xff00) << 8;
  }
  hit_pkt_word4 = HOST_ENDIAN_FLOAT();
  hit_pkt_word0 = hit_pkt_word0 & 0xff0000ff |
             ((hit_pkt_word0 >> 8 & 0xffff) >> 8 | (hit_pkt_word0 >> 8 & 0xff) << 8) << 8;
  protocol_send_server(2,k_hit_report_interval_ms,1,0,k_cmd_armor_hit_0x25,&hit_pkt_word0,k_armor_hit_payload_len);
  armor_type = *(byte *)(payload + 0x17) & 3;
  if (armor_type == 2) {
    GameState_SetLightEffectBits(k_light_bit_armor_hit_42);
    stimer_set_period_ms(g_game_attacked_42mm_timer,k_armor_hit_light_ms);
    float_word = g_game_attacked_42mm_timer;
  }
  else {
    if (armor_type != 1) {
      return;
    }
    GameState_SetLightEffectBits(k_light_bit_armor_hit_17);
    stimer_set_period_ms(g_game_attacked_17mm_timer,k_armor_hit_light_ms);
    float_word = g_game_attacked_17mm_timer;
  }
  stimer_reset(float_word);
  return;
}


