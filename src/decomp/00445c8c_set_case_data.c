/* 00445c8c set_case_data */

#define k_autotest_err_mode_off 7 /* error: auto-test mode is off */
#define k_autotest_err_bad_module 1 /* error: invalid module index */
#define k_autotest_err_bad_index 2 /* error: invalid case item index */
#define k_autotest_err_bad_length 4 /* error: payload shorter than the item range */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_module_mask_off 0xc /* module info field: observable bitmask */
#define k_autotest_module_case_cnt_off 0x14 /* module info field: case count */
#define k_autotest_module_case_tab_off 4 /* module info field: case table pointer */
#define k_autotest_case_stride 0x30 /* case entry stride */
#define k_autotest_item_type_off 0xc /* case entry field: value type id */
#define k_autotest_item_cb_off 0x28 /* case entry field: data formatter callback */
#define k_autotest_type_string 10 /* string value type id */
#define k_autotest_type_none 0xff /* type 0xff: no value */
#define k_autotest_req_module_off 0xf /* request field: module index */
#define k_autotest_req_item_off 0x11 /* request field: case item index */
#define k_autotest_req_data_off 0x13 /* request field: case data */
#define k_autotest_case_req_hdr_len 4 /* module+item ids before the case data */
#define k_autotest_case_payload_hdr_len 5 /* status + module/item ids */
#define k_autotest_case_data_max 0x127 /* max formatted case data bytes */
#define k_autotest_case_payload_max 300 /* max case reply payload bytes */
#define k_autotest_status_shift 0x18 /* status byte packed at the MSB */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_proto_cmd_autotest_case_data 0xf0 /* protocol cmd: case data */

void set_case_data(undefined4 proto_ctx,int request)

{
  bool len_underflow;
  int_u *p_case_item;
  int work_i;
  uint type_or_len;
  ushort reply_len;
  uint end_idx;
  uint item_idx;
  int p_case_list;
  byte *p_in;
  uint remaining;
  byte *p_payload;
  unsigned char __pad16[16]; unsigned char __frame[688];
#define reply_hdr (*( undefined4 * )( __frame + 0 ))
#define reply_hdr_b4 (*( undefined1 * )( __frame + 4 ))
#define cb_arg (*( undefined4 * )( __frame + 332 ))
#define data_len (*( ushort * )( __frame + 336 ))
#define status_buf (*( byte (*)[6] )( __frame + 338 ))

  undefined1 data_buf [295];
  undefined1 cfg_hdr [24];
  undefined1 *p_data_buf;
  ushort *p_data_len;

  byte *p_str_src;
  
  p_payload = (byte *)(request + k_autotest_req_data_off);
  if (g_autotest_mode == 0) {
    status_buf[0] = k_autotest_err_mode_off;
  }
  else {
    if (*(ushort *)(request + k_autotest_req_module_off) < k_autotest_module_count) {
      work_i = (&g_autotest_module_info_tab)[(uint)*(ushort *)(request + k_autotest_req_module_off) * k_autotest_module_info_stride];
      p_case_list = *(int_u *)(work_i + k_autotest_module_case_tab_off);
      end_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
      if ((end_idx < *(ushort *)(work_i + k_autotest_module_case_cnt_off)) &&
         (((int)(uint)*(byte *)(*(int_u *)(work_i + k_autotest_module_mask_off) + (uint)(*(ushort *)(request + k_autotest_req_item_off) >> 3)) >>
           (end_idx & 7) & 1U) != 0)) {
        /* Request payload length is a 12-bit field minus the 4-byte id header. */
        remaining = ((uint)*(byte *)(request + 2) | (*(byte *)(request + 1) & 0xf) << 8) - k_autotest_case_req_hdr_len & k_autotest_u16_mask;
        item_idx = end_idx;
        p_in = p_payload;
        do {
          type_or_len = (uint)*(byte *)(p_case_list + item_idx * k_autotest_case_stride + k_autotest_item_type_off);
          if (((end_idx < item_idx) &&
              (((int)(uint)*(byte *)(*(int_u *)(work_i + k_autotest_module_mask_off) + (item_idx >> 3)) >> (item_idx & 7) & 1U) != 0
              )) || (type_or_len == k_autotest_type_none)) break;
          if (type_or_len == k_autotest_type_string) {
            type_or_len = *p_in + 1;
            if (remaining < type_or_len) goto LAB_00445e6c;
            remaining = (remaining - 1) - (uint)*p_in;
          }
          else if (type_or_len < k_autotest_type_string) {
            type_or_len = (uint)*(byte *)((int)&k_autotest_observable_type_len_table + type_or_len);
            len_underflow = remaining < type_or_len;
            remaining = remaining - type_or_len;
            if (len_underflow) goto LAB_00445e6c;
          }
          else {
            type_or_len = 0;
          }
          item_idx = item_idx + 1 & k_autotest_u16_mask;
          p_in = p_in + type_or_len;
          remaining = remaining & k_autotest_u16_mask;
        } while (item_idx < *(ushort *)(work_i + k_autotest_module_case_cnt_off));
        if (remaining == 0) {
          end_idx = item_idx - 1 & k_autotest_u16_mask;
          status_buf[0] = 0;
        }
        else {
LAB_00445e6c:
          end_idx = 0;
          status_buf[0] = k_autotest_err_bad_length;
        }
      }
      else {
        status_buf[0] = k_autotest_err_bad_index;
        end_idx = 0;
      }
      goto LAB_00445e74;
    }
    status_buf[0] = k_autotest_err_bad_module;
  }
  end_idx = 0;
  p_case_list = 0;
LAB_00445e74:
  if (status_buf[0] == 0) {
    item_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
    p_case_item = (int_u *)(p_case_list + item_idx * k_autotest_case_stride);
    p_in = p_payload;
    if ((*p_case_item != 0) || (p_case_item[2] == 0)) {
      for (; item_idx <= end_idx; item_idx = item_idx + 1 & k_autotest_u16_mask) {
        p_case_item = (int_u *)(p_case_list + item_idx * k_autotest_case_stride);
        if (*(char *)(p_case_item + 3) == k_autotest_type_string) {
          remaining = (uint)*p_in;
          p_str_src = p_in + 1;
          memcpy((void *)*p_case_item,p_in + 1,remaining);
          *(undefined1 *)(*p_case_item + remaining) = 0;
          p_in = p_str_src + remaining;
        }
        else {
          work_i = autotest_value_copy((void *)*p_case_item,p_in);
          p_in = p_in + work_i;
        }
      }
    }
    p_case_list = p_case_list + (uint)*(ushort *)(request + k_autotest_req_item_off) * k_autotest_case_stride;
    if (*(int_u *)(p_case_list + k_autotest_item_cb_off) == 0) {
      reply_hdr_b4 = 0;
      reply_hdr = (uint)status_buf[0] << k_autotest_status_shift;
      memcpy((void *)((int)&reply_hdr + 1),(void *)(request + k_autotest_req_module_off),4);
      protocol_sendcfg_receiver
                (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
                 *(byte *)(request + 9) & k_autotest_flag_mask);
      p_payload = (byte *)&reply_hdr;
      reply_len = k_autotest_case_payload_hdr_len;
    }
    else {
      cb_arg = 0;
      memset(&reply_hdr,0,k_autotest_case_payload_max);
      data_len = 0;
      reply_hdr = CONCAT13(status_buf[0],reply_hdr._1_3_);
      memcpy((void *)((int)&reply_hdr + 1),(void *)(request + k_autotest_req_module_off),4);
      /* cb_arg reports the formatter output capacity (0x127 bytes). */
      cb_arg = CONCAT22(k_autotest_case_data_max,cb_arg._2_2_);
      p_data_buf = data_buf;
      p_data_len = &data_len;
      (**(code **)(p_case_list + k_autotest_item_cb_off))(p_payload,p_data_buf,p_data_len,cb_arg);
      /* end_idx reuse: temporarily holds the clamped reply length. */
      end_idx = data_len + k_autotest_case_payload_hdr_len;
      if (k_autotest_case_payload_max < end_idx) {
        end_idx = k_autotest_case_payload_max;
      }
      data_len = (ushort)end_idx;
      protocol_sendcfg_receiver
                (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
                 *(byte *)(request + 9) & k_autotest_flag_mask);
      p_payload = (byte *)&reply_hdr;
      reply_len = data_len;
    }
  }
  else {
    protocol_sendcfg_receiver
              (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
               *(byte *)(request + 9) & k_autotest_flag_mask);
    p_payload = status_buf;
    reply_len = 1;
  }
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_case_data,p_payload,reply_len);
  return;
}


