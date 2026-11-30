/* 004450dc req_get_group_info */

#define k_autotest_group_reply_size 0x6a /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_proto_cmd_autotest_group_info 0xe6 /* protocol cmd: group info */
#define k_autotest_stride16 0x10 /* module status / observable entry stride */
#define k_autotest_req_group_off 0x11 /* request field: list-groups selector */
#define k_autotest_req_index_off 0x12 /* request field: item index */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_group_stride 0x30 /* group entry stride */
#define k_autotest_reply_hdr_len 6 /* reply header bytes before the name */
#define k_autotest_flag_mask 0x1f /* low 5 bits: flags / bit index mask */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_group_info(undefined4 proto_ctx,int request)

{
  uint scan;
  int p_module_info;
  size_t name_len;
  undefined1 reply_status;
  uint bit_pos;
  uint byte_idx;
  ushort item_count;
  uint row_idx;
  uint row_count;
  int reply_len;
  char *name_str;
  unsigned char __pad16[16]; unsigned char __frame[65551];
#define reply_word (*( undefined4 * )( __frame + 0 ))
#define item_offset (*( short_u * )( __frame + 4 ))

  undefined1 name_buf [102];
  undefined1 cfg_hdr [32];
  
  /* Return the group (or observable) bit-range for one module/group index. */
  memset(&reply_word,0,k_autotest_group_reply_size);
  scan = (uint)*(ushort *)(request + 0xf);
  if ((scan < k_autotest_module_count) && ((&g_autotest_module_status_tab)[scan * k_autotest_stride16] == '\x01')) {
    if (*(char *)(request + k_autotest_req_group_off) == '\0') {
      item_count = (&g_autotest_module_obs_cnt_tab)[scan * 8];
    }
    else {
      item_count = (&g_autotest_module_group_cnt_tab)[scan * 8];
    }
    reply_status = 2;
    if (*(ushort *)(request + k_autotest_req_index_off) < item_count) goto LAB_0044517c;
  }
  else {
    reply_status = 1;
  }
  reply_word = CONCAT13(reply_status,reply_word._1_3_);
LAB_0044517c:
  reply_len = 1;
  if (reply_word._0_1_ == '\0') {
    p_module_info = (&g_autotest_module_info_tab)[scan * 4];
    reply_len = *(int_u *)(p_module_info + k_autotest_stride16);
    item_count = *(ushort *)(p_module_info + 0x16);
    if (*(char *)(request + k_autotest_req_group_off) != '\0') {
      reply_len = *(int_u *)(p_module_info + 0xc);
      item_count = *(ushort *)(p_module_info + 0x14);
    }
    row_count = (item_count >> 3) + 1 & k_autotest_byte_mask;
    scan = 0;
    for (byte_idx = 0; row_idx = byte_idx & k_autotest_byte_mask, row_idx < row_count; byte_idx = byte_idx + 1) {
      bit_pos = 0;
      do {
        if (((int)(uint)*(byte *)(reply_len + byte_idx) >> (bit_pos & k_autotest_flag_mask) & 1U) != 0) {
          if (scan == *(ushort *)(request + k_autotest_req_index_off)) {
            reply_word = reply_word & 0xff0000ff | ((byte_idx & 0x1fff) * 8 + bit_pos & 0xffff) << 8;
          }
          else if (scan == *(ushort *)(request + k_autotest_req_index_off) + 1) {
            item_offset = (((ushort)bit_pos & k_autotest_byte_mask) - (short)(reply_word >> 8)) + (short)row_idx * 8;
            goto LAB_00445298;
          }
          scan = scan + 1 & k_autotest_byte_mask;
        }
        bit_pos = bit_pos + 1;
      } while (bit_pos != 8);
    }
LAB_00445298:
    if (row_idx == row_count) {
      item_offset = item_count - (short)(reply_word >> 8);
    }
    scan = reply_word >> 8 & 0xffff;
    if (*(char *)(request + k_autotest_req_group_off) == '\0') {
      name_str = *(char **)(*(int_u *)(p_module_info + 8) + scan * k_autotest_stride16 + 4);
    }
    else {
      name_str = *(char **)(*(int_u *)(p_module_info + 4) + scan * k_autotest_group_stride + 4);
    }
    name_len = strlen(name_str);
    reply_word = CONCAT31(reply_word._0_3_,(char)name_len);
    memcpy(name_buf,name_str,name_len & k_autotest_byte_mask);
    reply_len = (reply_word & k_autotest_byte_mask) + k_autotest_reply_hdr_len;
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_group_info,&reply_word,reply_len);
  return;
}


