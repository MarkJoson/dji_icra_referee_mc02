/* 00445348 req_get_case_item_info */

#define k_autotest_case_reply_size 0x51 /* case-item info reply buffer bytes */
#define k_autotest_module_last_idx 0x1d /* last valid module index */
#define k_autotest_status_stride 0x10 /* module status table index stride */
#define k_autotest_module_info_stride 4 /* module info table index stride */
#define k_autotest_module_mask_off 0xc /* module info field: observable bitmask */
#define k_autotest_module_case_cnt_off 0x14 /* module info field: case count */
#define k_autotest_module_case_tab_off 4 /* module info field: case table pointer */
#define k_autotest_case_stride 0x30 /* case entry stride */
#define k_autotest_item_key_off 4 /* case entry field: key string pointer */
#define k_autotest_item_name_off 8 /* case entry field: display name pointer */
#define k_autotest_item_type_off 0xc /* case entry field: value type id */
#define k_autotest_item_low_off 0x10 /* case entry field: low bound (double/u64) */
#define k_autotest_item_high_off 0x18 /* case entry field: high bound (double/u64) */
#define k_autotest_item_flag_off 0x20 /* case entry field: flag byte */
#define k_autotest_item_aux_off 0x24 /* case entry field: second string (unit/desc) */
#define k_autotest_req_module_off 0xf /* request field: module index */
#define k_autotest_req_item_off 0x11 /* request field: case item index */
#define k_autotest_req_delta_off 0x13 /* request field: case item delta */
#define k_autotest_byte_mask 0xff /* byte truncation mask */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_case_pair_len_u8 2 /* two 1-byte encoded values */
#define k_autotest_case_pair_len_u16 4 /* two 2-byte encoded values */
#define k_autotest_case_pair_len_u32 0xd /* two 4-byte encoded values */
#define k_autotest_case_pair_len_u64 0x15 /* two 8-byte encoded values */
#define k_autotest_case_reply_hdr_len 5 /* status,type,name_len,flag,desc_len */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_proto_cmd_autotest_case_item 0xe4 /* protocol cmd: case item info */

void req_get_case_item_info(undefined4 proto_ctx,int request)

{
  byte reply_status;
  int reply_len;
  size_t aux_str_len;
  undefined2 bound_lo_word;
  undefined2 bound_hi_word;
  uint item_idx;
  byte *p_copy_dst;
  uint next_idx;
  int p_case_item;
  undefined4 bound_hi_word0;
  undefined4 bound_hi_word1;
  size_t name_len;
  undefined8 bound_hi_wide;
  unsigned char __pad16[16]; unsigned char __frame[332];
#define reply_buf (*( byte (*)[4] )( __frame + 0 ))
#define reply_desc_len (*( undefined1 * )( __frame + 4 ))
#define reply_val_b0 (*( undefined1 * )( __frame + 5 ))
#define reply_val_b1 (*( undefined1 * )( __frame + 6 ))
#define reply_val_b2 (*( undefined1 * )( __frame + 7 ))
#define reply_val_b3 (*( undefined1 * )( __frame + 8 ))
#define cfg_hdr (*( undefined8 * )( __frame + 88 ))
#define bound_lo_conv (*( undefined8 * )( __frame + 112 ))

  undefined1 reply_val_b4_7 [4];
  undefined1 reply_val_b8_on [75];

  memset(reply_buf,0,k_autotest_case_reply_size);
  item_idx = (uint)*(ushort *)(request + k_autotest_req_item_off);
  next_idx = (uint)*(ushort *)(request + k_autotest_req_module_off);
  reply_status = 1;
  if (k_autotest_module_last_idx < next_idx) {
LAB_00445478:
    reply_buf[0] = reply_status;
    reply_len = 1;
    goto LAB_00445480;
  }
  reply_status = 1;
  if ((&g_autotest_module_status_tab)[next_idx * k_autotest_status_stride] != '\x01') goto LAB_00445478;
  /* reply_len holds the module-info pointer before becoming the reply length. */
  reply_len = (&g_autotest_module_info_tab)[next_idx * k_autotest_module_info_stride];
  p_case_item = *(int_u *)(reply_len + k_autotest_module_case_tab_off);
  reply_status = 2;
  if ((*(ushort *)(reply_len + k_autotest_module_case_cnt_off) <= item_idx) ||
     (reply_status = 2,
     ((int)(uint)*(byte *)(*(int_u *)(reply_len + k_autotest_module_mask_off) + (uint)(*(ushort *)(request + k_autotest_req_item_off) >> 3)) >>
      (item_idx & 7) & 1U) == 0)) goto LAB_00445478;
  next_idx = *(ushort *)(request + k_autotest_req_delta_off) + item_idx & k_autotest_u16_mask;
  if (*(ushort *)(reply_len + k_autotest_module_case_cnt_off) <= next_idx) {
    reply_status = 3;
    goto LAB_00445478;
  }
  if (*(ushort *)(request + k_autotest_req_delta_off) != 0) {
    reply_len = strcmp(*(char **)(p_case_item + item_idx * k_autotest_case_stride + k_autotest_item_key_off),*(char **)(p_case_item + next_idx * k_autotest_case_stride + k_autotest_item_key_off));
    reply_status = 3;
    if (reply_len != 0) goto LAB_00445478;
  }
  p_case_item = p_case_item + next_idx * k_autotest_case_stride;
  name_len = 0;
  if (*(char **)(p_case_item + k_autotest_item_name_off) != (char *)0x0) {
    name_len = strlen(*(char **)(p_case_item + k_autotest_item_name_off));
    name_len = name_len & k_autotest_byte_mask;
  }
  if (*(char **)(p_case_item + k_autotest_item_aux_off) == (char *)0x0) {
    aux_str_len = 0;
  }
  else {
    aux_str_len = strlen(*(char **)(p_case_item + k_autotest_item_aux_off));
    aux_str_len = aux_str_len & k_autotest_byte_mask;
  }
  reply_buf[1] = *(byte *)(p_case_item + k_autotest_item_type_off);
  reply_buf[3] = *(undefined1 *)(p_case_item + k_autotest_item_flag_off);
  reply_buf[2] = (byte)name_len;
  reply_desc_len = (undefined1)aux_str_len;
  bound_hi_word1 = *(undefined4 *)(p_case_item + k_autotest_item_high_off + 4);
  bound_hi_word0 = *(undefined4 *)(p_case_item + k_autotest_item_high_off);
  bound_hi_wide = *(undefined8 *)(p_case_item + k_autotest_item_high_off);
  /* Encode the low/high bounds into reply_buf; cfg_hdr doubles as value scratch. */
  switch((uint)reply_buf[1]) {
  case 0:
  case 10:
    reply_val_b0 = __fixunsdfsi();
    reply_val_b1 = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_004455f8;
  case 1:
    bound_lo_word = __fixunsdfsi();
    bound_lo_conv._0_4_ = CONCAT22(bound_lo_word,bound_lo_conv._2_2_);
    bound_hi_word = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_0044562c;
  case 2:
    bound_lo_conv._0_4_ = __fixunsdfsi();
    cfg_hdr._0_4_ = __fixunsdfsi(bound_hi_word0,bound_hi_word1);
    goto LAB_00445664;
  case 3:
    bound_lo_conv = __fixunsdfdi();
    bound_hi_wide = __fixunsdfdi(bound_hi_word0,bound_hi_word1);
    break;
  case 4:
    reply_val_b0 = __fixdfsi();
    reply_val_b1 = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_004455f8:
    reply_len = k_autotest_case_pair_len_u8;
LAB_0044575c:
    reply_len = reply_len + k_autotest_case_reply_hdr_len;
    goto LAB_00445760;
  case 5:
    bound_lo_word = __fixdfsi();
    bound_lo_conv._0_4_ = CONCAT22(bound_lo_word,bound_lo_conv._2_2_);
    bound_hi_word = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_0044562c:
    reply_val_b0 = (undefined1)((ushort)bound_lo_word >> 8);
    reply_val_b1 = (undefined1)bound_lo_word;
    cfg_hdr._0_4_ = CONCAT22(bound_hi_word,cfg_hdr._2_2_);
    reply_val_b2 = (undefined1)((ushort)bound_hi_word >> 8);
    reply_val_b3 = (undefined1)bound_hi_word;
    reply_len = k_autotest_case_pair_len_u16;
    goto LAB_0044575c;
  case 6:
    bound_lo_conv._0_4_ = __fixdfsi();
    cfg_hdr._0_4_ = __fixdfsi(bound_hi_word0,bound_hi_word1);
LAB_00445664:
    memcpy(&reply_val_b0,&bound_lo_conv,4);
    memcpy(reply_val_b4_7,&cfg_hdr,4);
    reply_len = k_autotest_case_pair_len_u32;
    goto LAB_00445760;
  case 7:
    bound_lo_conv = __fixdfdi();
    bound_hi_wide = __fixdfdi(bound_hi_word0,bound_hi_word1);
    break;
  case 8:
    reply_len = reply_buf[1] + k_autotest_case_reply_hdr_len;
    bound_lo_conv._0_4_ = __truncdfsf2();
    cfg_hdr._0_4_ = __truncdfsf2(bound_hi_word0,bound_hi_word1);
    memcpy(&reply_val_b0,&bound_lo_conv,4);
    memcpy(reply_val_b4_7,&cfg_hdr,4);
    goto LAB_00445760;
  case 9:
    bound_lo_conv = *(undefined8 *)(p_case_item + k_autotest_item_low_off);
    break;
  default:
    reply_len = 0;
    goto LAB_0044575c;
  }
  cfg_hdr = bound_hi_wide;
  memcpy(&reply_val_b0,&bound_lo_conv,8);
  memcpy(reply_val_b8_on,&cfg_hdr,8);
  reply_len = k_autotest_case_pair_len_u64;
LAB_00445760:
  if (name_len != 0) {
    p_copy_dst = reply_buf + reply_len;
    reply_len = reply_len + name_len;
    memcpy(p_copy_dst,*(void **)(p_case_item + k_autotest_item_name_off),name_len);
  }
  if (aux_str_len != 0) {
    p_copy_dst = reply_buf + reply_len;
    reply_len = reply_len + aux_str_len;
    memcpy(p_copy_dst,*(void **)(p_case_item + k_autotest_item_aux_off),aux_str_len);
  }
LAB_00445480:
  protocol_sendcfg_receiver
            (&cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(&cfg_hdr,k_proto_cmd_autotest_case_item,reply_buf,reply_len);
  return;
}


