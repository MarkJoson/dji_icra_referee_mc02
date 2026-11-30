/* 0042651c mon_version_info_cb (was FUN_0042651c) */
void mon_version_info_cb(undefined4 unused_ctx,int event_msg) __asm__("FUN_0042651c");
void mon_version_info_cb(undefined4 unused_ctx,int event_msg)

{
  /* wave 2: reply holds loader/app versions and the wifi MAC for cmd 0x80. */
  /* wave 2: stack buffers and split packet fields renamed. */
  uint version_val;
  undefined1 sendcfg_ctx [24];
  unsigned char __pad16[16]; unsigned char __frame[65300];
#define loader_version_be (*( uint * )( __frame + 0 ))
#define app_version_be (*( uint * )( __frame + 4 ))
#define mac_buf_word0 (*( undefined4 * )( __frame + 8 ))
#define mac_buf_word1 (*( undefined4 * )( __frame + 12 ))
#define mac_buf_word2 (*( undefined4 * )( __frame + 16 ))
#define mac_buf_word3 (*( undefined4 * )( __frame + 20 ))

  if ((*(byte *)(event_msg + 8) ^ 0x80) < 2) {
    loader_version_be = 0;
    app_version_be = 0;
    mac_buf_word0 = 0;
    mac_buf_word1 = 0;
    mac_buf_word2 = 0;
    mac_buf_word3 = 0;
    version_val = sysparam_get_appver();
    app_version_be = version_val << 0x18 | version_val >> 0x18 | (version_val & 0xff0000) >> 8 | (version_val & 0xff00) << 8;
    version_val = sysparam_get_loaderver();
    loader_version_be = version_val << 0x18 | version_val >> 0x18 | (version_val & 0xff0000) >> 8 | (version_val & 0xff00) << 8;
    mac_buf_word0 = 0xffffffff;
    mac_buf_word1 = 0xffffffff;
    mac_buf_word2 = 0xffffffff;
    wifi_get_mac(&mac_buf_word0);
    protocol_sendcfg_receiver
              (sendcfg_ctx,*(undefined1 *)(event_msg + 8),*(byte *)(event_msg + 9) >> 5,
               *(byte *)(event_msg + 9) & 0x1f);
    protocol_send_v0(sendcfg_ctx,0x80,&loader_version_be,0x18);
  }
  return;
}


