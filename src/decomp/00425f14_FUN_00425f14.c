/* 00425f14 module_mon_set_country_code_cb (was FUN_00425f14) */
#define k_country_code_set_cmd 0x1406
void module_mon_set_country_code_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425f14");
void module_mon_set_country_code_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: country_code comes from the payload; set_result is the 1-byte apply status. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint country_code;
  int apply_ret;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define set_result (*( undefined1 (*)[8] )( __frame + 0 ))
  country_code = *(uint *)(event_msg + 0xf);
  country_code = country_code << 0x18 | country_code >> 0x18 | country_code >> 8 & 0xff00 | (country_code & 0xff00) << 8;
  *(uint *)(event_msg + 0xf) = country_code;
  set_result[0] = 0;
  apply_ret = set_country_code(country_code,1);
  if (apply_ret != *(int_u *)(event_msg + 0xf)) {
    set_result[0] = 1;
  }
  set_country_code(*(int_u *)(event_msg + 0xf),0);
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_country_code_set_cmd,set_result,1);
  return;
}


