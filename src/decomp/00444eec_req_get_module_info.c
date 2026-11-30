/* 00444eec req_get_module_info */

#define k_autotest_module_info_reply_size 0x6c /* reply buffer bytes */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_name_max 0xff /* module name length bound */
#define k_proto_cmd_autotest_module_info 0xe8 /* protocol cmd: module info */
#define k_autotest_status_stride 0x10 /* module status table stride */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_module_info(undefined4 proto_ctx,int request)

{
  uint scan_idx;
  size_t name_len;
  uint module_idx;
  uint remaining;
  char *name_str;
  size_t copy_len;
  int reply_len;
  undefined4 *p_module_info;
  unsigned char __pad16[16]; unsigned char __frame[271];
#define reply_word (*( undefined4 * )( __frame + 0 ))
#define group_cnt (*( undefined2 * )( __frame + 4 ))
#define obs_cnt (*( undefined2 * )( __frame + 6 ))

  undefined1 name_buf [100];
  undefined1 cfg_hdr [32];
  
  /* Walk the module table and return one module name plus group/observable counts. */
  memset(&reply_word,0,k_autotest_module_info_reply_size);
  remaining = (uint)*(ushort *)(request + 0xf);
  scan_idx = 0;
  if (remaining < (uint)g_autotest_module_ok_cnt + (uint)g_autotest_module_fail_cnt) {
    do {
      module_idx = scan_idx & 0xffff;
      if ((&g_autotest_module_status_tab)[scan_idx * k_autotest_status_stride] != '\0') {
        if (remaining == 0) {
          if ((&g_autotest_module_status_tab)[scan_idx * k_autotest_status_stride] != '\x01') {
            reply_word = CONCAT13(1,reply_word._1_3_);
          }
          goto LAB_00444fb0;
        }
        remaining = remaining - 1 & 0xffff;
      }
      scan_idx = scan_idx + 1;
    } while (scan_idx != k_autotest_module_count);
    module_idx = k_autotest_module_count;
  }
  else {
    reply_word = CONCAT13(2,reply_word._1_3_);
    module_idx = 0;
  }
LAB_00444fb0:
  if (reply_word._0_1_ == '\x02') {
    reply_len = 1;
  }
  else {
    scan_idx = reply_word & 0xff0000ff | module_idx << 8;
    reply_word = scan_idx;
    if (reply_word._0_1_ == '\0') {
      p_module_info = (undefined4 *)(&g_autotest_module_info_tab)[module_idx * 4];
      name_len = strlen((char *)*p_module_info);
      group_cnt = (&g_autotest_module_group_cnt_tab)[module_idx * 8];
      obs_cnt = (&g_autotest_module_obs_cnt_tab)[module_idx * 8];
      reply_word = CONCAT31(reply_word._0_3_,(char)name_len);
      memcpy(name_buf,(void *)*p_module_info,name_len & k_autotest_name_max);
      reply_len = (name_len & k_autotest_name_max) + 8;
    }
    else {
      group_cnt = (&g_autotest_module_group_cnt_tab)[module_idx * 8];
      p_module_info = (undefined4 *)(&g_autotest_module_info_tab)[module_idx * 4];
      obs_cnt = (&g_autotest_module_obs_cnt_tab)[module_idx * 8];
      name_str = (char *)*p_module_info;
      if (name_str != (char *)0x0) {
        name_len = strlen(name_str);
        copy_len = k_autotest_name_max;
        if ((name_len & 0xffff) < k_autotest_name_max) {
          copy_len = name_len & k_autotest_name_max;
        }
        reply_word = CONCAT31(reply_word._0_3_,(char)copy_len);
        memcpy(name_buf,(void *)*p_module_info,copy_len);
      }
      reply_len = (reply_word & k_autotest_name_max) + 8;
    }
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_module_info,&reply_word,reply_len);
  return;
}


