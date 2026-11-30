/* 00445bc8 set_module_obse_send_frequency */

#define k_autotest_err_mode_off 7 /* error: auto-test mode is off */
#define k_autotest_module_count 0x1e /* max module entries */
#define k_autotest_max_send_freq 0x32 /* cap the per-module send frequency */
#define k_autotest_freq_stride 0x10 /* per-module frequency table stride */
#define k_proto_cmd_autotest_set_freq 0xee /* protocol cmd: set observable frequency */
#define k_autotest_flag_mask 0x1f /* low 5 bits of the request flags byte */
#define k_autotest_flag_shift 5 /* flags byte: severity in the high 3 bits */

void set_module_obse_send_frequency(undefined4 proto_ctx,int request)

{
  uint module_idx;
  byte freq;
  undefined1 cfg_hdr [24];
  unsigned char __pad16[16]; unsigned char __frame[20];
#define reply_byte (*( undefined1 (*)[12] )( __frame + 0 ))
  /* Clamp and store the per-module observable send frequency, or return an error code. */
  reply_byte[0] = 0;
  if (g_autotest_mode == 0) {
    reply_byte[0] = k_autotest_err_mode_off;
  }
  else {
    module_idx = (uint)*(ushort *)(request + 0xf);
    if (module_idx < k_autotest_module_count) {
      if ((&g_autotest_module_obs_cnt_tab)[module_idx * 8] == 0) {
        reply_byte[0] = 9;
      }
      else {
        freq = *(byte *)(request + 0x11);
        if (k_autotest_max_send_freq < freq) {
          freq = k_autotest_max_send_freq;
        }
        (&g_autotest_module_obs_freq_tab)[module_idx * k_autotest_freq_stride] = freq;
      }
    }
    else {
      reply_byte[0] = 1;
    }
  }
  protocol_sendcfg_receiver
            (cfg_hdr,*(undefined1 *)(request + 8),*(byte *)(request + 9) >> k_autotest_flag_shift,
             *(byte *)(request + 9) & k_autotest_flag_mask);
  protocol_send_v0(cfg_hdr,k_proto_cmd_autotest_set_freq,reply_byte,1);
  return;
}


