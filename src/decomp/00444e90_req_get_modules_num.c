/* 00444e90 req_get_modules_num */

#define k_proto_cmd_autotest_modules_num 0xea /* protocol cmd: module pass/fail counts */
#define k_autotest_modules_num_len 4 /* two u16 counters */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void req_get_modules_num(undefined4 proto_ctx,int request)

{
  undefined1 cfg_hdr [24];
  unsigned char __pad16[16]; unsigned char __frame[250];
#define ok_count (*( undefined2 * )( __frame + 0 ))
#define fail_count (*( undefined2 * )( __frame + 2 ))

  /* Reply with the passed/failed module counters. */
  ok_count = g_autotest_module_ok_cnt;
  fail_count = g_autotest_module_fail_cnt;
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_modules_num,&ok_count,k_autotest_modules_num_len);
  return;
}


