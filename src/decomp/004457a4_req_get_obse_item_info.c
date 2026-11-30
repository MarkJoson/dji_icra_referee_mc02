/* 004457a4 req_get_obse_item_info */

#define k_autotest_obse_reply_size 0x67 /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_proto_cmd_autotest_obse_item 0xe2 /* protocol cmd: observable item info */
#define k_autotest_stride16 0x10 /* module status / observable entry stride */
#define k_autotest_req_obse_idx_off 0x11 /* request field: observable index */
#define k_autotest_req_obse_delta_off 0x13 /* request field: observable delta */
#define k_autotest_u16_mask 0xffff /* 16-bit truncation mask */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_obse_item_info(undefined4 proto_ctx,int request)

{
  uint item_idx;
  size_t name_len;
  uint module_idx;
  int p_item;
  char *name_str;
  uint next_idx;
  int reply_len;
  unsigned char __pad16[16]; unsigned char __frame[242];
#define reply_status (*( char * )( __frame + 0 ))
#define item_type (*( undefined1 * )( __frame + 1 ))
#define name_len_byte (*( undefined1 * )( __frame + 2 ))

  undefined1 name_buf [101];
  undefined1 cfg_hdr [28];
  
  /* Validate the requested observable and return its type byte plus name. */
  memset(&reply_status,0,k_autotest_obse_reply_size);
  item_idx = (uint)*(ushort *)(request + k_autotest_req_obse_idx_off);
  module_idx = (uint)*(ushort *)(request + 0xf);
  next_idx = *(ushort *)(request + k_autotest_req_obse_delta_off) + item_idx & k_autotest_u16_mask;
  if ((module_idx < k_autotest_module_count) && ((&g_autotest_module_status_tab)[module_idx * k_autotest_stride16] == '\x01')) {
    reply_len = (&g_autotest_module_info_tab)[module_idx * 4];
    p_item = *(int_u *)(reply_len + 8);
    if ((item_idx < *(ushort *)(reply_len + 0x16)) &&
       (((int)(uint)*(byte *)(*(int_u *)(reply_len + k_autotest_stride16) + (uint)(*(ushort *)(request + k_autotest_req_obse_idx_off) >> 3)) >>
         (item_idx & 7) & 1U) != 0)) {
      if ((*(ushort *)(reply_len + 0x16) <= next_idx) ||
         ((*(ushort *)(request + k_autotest_req_obse_delta_off) != 0 &&
          (reply_len = strcmp(*(char **)(p_item + item_idx * k_autotest_stride16 + 4),*(char **)(p_item + next_idx * k_autotest_stride16 + 4))
          , reply_len != 0)))) {
        reply_status = '\x03';
      }
    }
    else {
      reply_status = '\x02';
    }
  }
  else {
    reply_status = '\x01';
    p_item = 0;
  }
  reply_len = 1;
  if (reply_status == '\0') {
    p_item = p_item + next_idx * k_autotest_stride16;
    item_type = *(undefined1 *)(p_item + 0xc);
    name_str = *(char **)(p_item + 8);
    name_len = strlen(name_str);
    name_len_byte = (undefined1)name_len;
    reply_len = (name_len & 0xff) + 3;
    memcpy(name_buf,name_str,name_len & 0xff);
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_obse_item,&reply_status,reply_len);
  return;
}


