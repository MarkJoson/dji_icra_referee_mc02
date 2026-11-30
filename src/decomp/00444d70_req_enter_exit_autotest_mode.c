/* 00444d70 req_enter_exit_autotest_mode */

#define k_autotest_reply_kind 3 /* reply kind: auto-test mode */
#define k_autotest_status_stride 0x10 /* module status table stride */
#define k_autotest_status_tab_end 0x1897b7c /* end of module status table */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */
#define k_autotest_reply_len 0x14 /* mode reply payload length */
#define k_proto_cmd_autotest_mode 0xec /* protocol cmd: enter/exit auto-test */

void req_enter_exit_autotest_mode(undefined4 proto_ctx,int request)

{
  char *p_status;
  unsigned char __pad16[16]; unsigned char __frame[252];
#define reply_status (*( undefined1 * )( __frame + 0 ))
#define reply_kind (*( undefined4 * )( __frame + 1 ))

  undefined1 env_name_buf [103];
  undefined1 cfg_hdr [28];
  
  /* Enter, exit, or query auto-test mode and answer with a status/kind payload. */
  reply_status = 0;
  reply_kind = k_autotest_reply_kind;
  memcpy(env_name_buf,"RM_MC_AUTOTEST_",0xf);
  if (*(char *)(request + 0xf) == '\0') {
    if (g_autotest_mode == 0) {
      reply_status = 2;
    }
    else {
      g_autotest_mode = 0;
    }
  }
  else if (g_autotest_mode == 0) {
    g_autotest_mode = 1;
    g_autotest_receiver_ctx._0_1_ = *(undefined1 *)(request + 8);
    g_autotest_receiver_ctx._1_1_ = *(undefined1 *)(request + 9);
    p_status = &g_autotest_module_status_tab;
    do {
      if (*p_status == '\x01') {
        p_status[1] = *(char *)(*(int_u *)(p_status + -8) + 0x18);
      }
      p_status = p_status + k_autotest_status_stride;
    } while (p_status != (char *)k_autotest_status_tab_end);
  }
  else {
    reply_status = 1;
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_mode,&reply_status,k_autotest_reply_len);
  return;
}


