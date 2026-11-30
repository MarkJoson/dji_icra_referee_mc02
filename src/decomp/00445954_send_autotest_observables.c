/* 00445954 send_autotest_observables */

/* WARNING: Removing unreachable block (ram,0x00445a30) */

#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_status_stride 0x10 /* status/frequency table index stride */
#define k_autotest_obs_cnt_stride 8 /* observable count table index stride */
#define k_autotest_last_send_stride 4 /* last-send timestamp table index stride */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_obs_payload_max 0x126 /* observable payload bytes */
#define k_autotest_obs_payload_size 300 /* payload buffer bytes incl. header */
#define k_autotest_reply_hdr_len 6 /* module index + timestamp header bytes */
#define k_autotest_tick_ms 0x14 /* timestamp unit (ms per tick) */
#define k_autotest_ms_per_sec 1000 /* milliseconds per second */
#define k_autotest_type_string 10 /* string observable type id */
#define k_autotest_item_str_len_off 0xe /* observable entry: string length field */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_ctx_type_shift 0x15 /* receiver ctx: module type bit offset */
#define k_autotest_ctx_type_mask 7 /* receiver ctx: module type mask */
#define k_autotest_ctx_attr_shift 0x10 /* receiver ctx: module attr bit offset */
#define k_autotest_ctx_attr_mask 0x1f /* receiver ctx: module attr mask */
#define k_proto_cmd_autotest_observables 0xe0 /* protocol cmd: observable values */

void send_autotest_observables(void)

{
  short obs_count;
  int now_ms;
  undefined4 stamp_ms;
  uint value_len;
  void *copy_dst;
  uint type_or_len;
  int work_i;
  uint remaining;
  undefined4 *p_observable;
  uint module_idx;
  short obs_idx;
  undefined1 *p_out;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define payload_module_idx (*( undefined2 * )( __frame + 0 ))
#define payload_time_lo (*( undefined2 * )( __frame + 2 ))
#define payload_time_hi (*( undefined2 * )( __frame + 4 ))
#define time_ticks (*( undefined4 * )( __frame + 324 ))
#define copy_len (*( uint * )( __frame + 328 ))

  undefined1 payload_buf [294];
  undefined1 cfg_hdr [24];

  module_idx = 0;
  if (g_autotest_mode != 0) {
    for (; module_idx < k_autotest_module_count; module_idx = module_idx + 1 & k_autotest_u16_mask) {
      work_i = module_idx * k_autotest_status_stride;
      if ((((&g_autotest_module_status_tab)[work_i] == '\x01') && ((&g_autotest_module_obs_cnt_tab)[module_idx * k_autotest_obs_cnt_stride] != 0)) &&
         ((&g_autotest_module_obs_freq_tab)[work_i] != '\0')) {
        now_ms = autotest_port_get_systime_ms();
        if ((byte)(&g_autotest_module_obs_freq_tab)[work_i] == 0) {
          trap(0x1c00);
        }
        if (k_autotest_ms_per_sec / (byte)(&g_autotest_module_obs_freq_tab)[work_i] < (uint)(now_ms - (&g_autotest_module_last_send_ms_tab)[module_idx * k_autotest_last_send_stride])) {
          /* Timestamp tag is stored in 20 ms units in the payload header. */
  time_ticks = autotest_port_get_systime_ms();
          time_ticks = time_ticks / k_autotest_tick_ms;
          p_out = payload_buf;
          memset(&payload_module_idx,0,k_autotest_obs_payload_size);
          p_observable = *(undefined4 **)((&g_autotest_module_info_tab)[module_idx * k_autotest_module_info_stride] + 8);
          obs_count = *(short_u *)((&g_autotest_module_info_tab)[module_idx * k_autotest_module_info_stride] + 0x16);
          stamp_ms = autotest_port_get_systime_ms();
          (&g_autotest_module_last_send_ms_tab)[module_idx * k_autotest_last_send_stride] = stamp_ms;
          payload_module_idx = (undefined2)module_idx;
          payload_time_lo = time_ticks._0_2_;
          remaining = k_autotest_obs_payload_max;
          payload_time_hi = time_ticks._2_2_;
          /* Pack observable values: strings as len+bytes, others by type width. */
          for (obs_idx = 0; obs_idx != obs_count; obs_idx = obs_idx + 1) {
            type_or_len = (uint)*(byte *)(p_observable + 3);
            if (type_or_len == k_autotest_type_string) {
              type_or_len = (uint)*(ushort *)((int)p_observable + k_autotest_item_str_len_off);
              if (type_or_len == 0) {
                type_or_len = strlen((char *)*p_observable);
              }
              value_len = type_or_len & k_autotest_byte_mask;
              if (remaining < value_len + 1) goto LAB_00445b90;
              *p_out = (char)type_or_len;
              remaining = (remaining - 1) - value_len;
              copy_len = value_len;
              copy_dst = memcpy(p_out + 1,(void *)*p_observable,value_len);
              p_out = (undefined1 *)((int)copy_dst + copy_len);
            }
            else {
              value_len = 0;
              if ((type_or_len < k_autotest_type_string) &&
                 (value_len = (uint)*(byte *)((int)&k_autotest_observable_type_len_table + type_or_len), remaining < value_len))
              goto LAB_00445b90;
              remaining = remaining - value_len;
              work_i = autotest_value_copy(p_out,*p_observable);
              p_out = p_out + work_i;
            }
            remaining = remaining & k_autotest_u16_mask;
            p_observable = p_observable + 4;
          }
          protocol_sendcfg_receiver
                    (cfg_hdr,g_autotest_receiver_ctx._0_1_,g_autotest_receiver_ctx >> k_autotest_ctx_type_shift & k_autotest_ctx_type_mask,
                     g_autotest_receiver_ctx >> k_autotest_ctx_attr_shift & k_autotest_ctx_attr_mask);
          protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_observables,&payload_module_idx,(k_autotest_obs_payload_max - remaining & k_autotest_u16_mask) + k_autotest_reply_hdr_len);
        }
      }
LAB_00445b90:
    }
  }
  return;
}


