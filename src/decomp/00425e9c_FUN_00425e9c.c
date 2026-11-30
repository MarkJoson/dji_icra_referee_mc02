/* 00425e9c module_mon_get_country_code_cb (was FUN_00425e9c) */
#define k_country_code_get_cmd 0x1407
void module_mon_get_country_code_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_00425e9c");
void module_mon_get_country_code_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: country_code is stored byte-swapped for the cmd 0x1407 reply. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint country_code;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define country_code_be (*( uint (*)[2] )( __frame + 0 ))
  country_code = get_country_code();
  country_code_be[0] = country_code << 0x18 | country_code >> 0x18 | country_code >> 8 & 0xff00 | (country_code & 0xff00) << 8;
  protocol_sendcfg_receiver
            (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
             *(byte *)(event_msg + 9) & 0x1f);
  protocol_send_v0(sendcfg_ctx,k_country_code_get_cmd,country_code_be,4);
  return;
}


