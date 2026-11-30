/* 004239c4 light_manager_show_revive_progress_ch1 (was FUN_004239c4) */
/* file-local revive-effect constants */
#define k_light_revive_brightness 0x4b /* brightness byte in the revive payload */
#define k_light_revive_payload_len 0x13 /* revive command payload bytes */
#define k_cmd_light_revive_0x1160 0x1160 /* revive-progress command id */

void light_manager_show_revive_progress_ch1(void) __asm__("FUN_004239c4");
void light_manager_show_revive_progress_ch1(void)

{
  uint state_val;
  int progress;
  uint cached_val;
  undefined1 sendcfg_req_buf [24];
  undefined1 revive_pkt;
  unsigned char __pad16[16]; unsigned char __frame[281];
#define revive_pkt_b0 (*( undefined1 * )( __frame + 0 ))
#define revive_pkt_b1 (*( undefined1 * )( __frame + 1 ))
#define revive_pkt_b2 (*( undefined1 * )( __frame + 2 ))
#define revive_pkt_b3 (*( undefined1 * )( __frame + 3 ))
#define revive_pkt_b4 (*( undefined1 * )( __frame + 4 ))
#define revive_pkt_b5 (*( undefined1 * )( __frame + 5 ))
#define revive_pkt_w6 (*( undefined4 * )( __frame + 6 ))
#define revive_pkt_color_be (*( uint * )( __frame + 10 ))
#define revive_pkt_w14 (*( undefined4 * )( __frame + 14 ))

  if (((g_light_fx_tick_a < 3) ||
      (cached_val = (uint)g_light_game_level, state_val = GameState_GetLevel(), cached_val != state_val)) ||
     (cached_val = (uint)g_light_game_progress, state_val = GameState_GetProgress(), cached_val != state_val)) {
    g_light_game_level = GameState_GetLevel();
    g_light_game_progress = GameState_GetProgress();
    if ((g_light_game_level == 0) || (progress = GameState_GetProgress(), progress != 5)) {
      light_manager_send_reset_cmd_0x1162(2);
      light_manager_send_solid_cmd_0x1154(2,g_light_active_color);
    }
    else {
      light_manager_send_reset_cmd_0x1162(2);
      light_manager_send_solid_cmd_0x1154(2,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8)
      ;
      revive_pkt_b1 = GameState_GetLevel();
      revive_pkt_b0 = 2;
      revive_pkt_b2 = 1;
      revive_pkt_b3 = 1;
      revive_pkt_b4 = k_light_revive_brightness;
      revive_pkt_b5 = 0;
      revive_pkt_w6 = 0xdc000000;
      revive_pkt_color_be = (g_light_active_color >> 0x10 & 0xff) << 8 | (g_light_active_color >> 0x18) << 0x10 |
                 (g_light_active_color >> 8) << 0x18;
      revive_pkt_w14 = 0;
      protocol_sendcfg_receiver(sendcfg_req_buf,5,0,0);
      protocol_sendcfg_version(sendcfg_req_buf,1);
      protocol_sendcfg_attr(sendcfg_req_buf,1,0,0,0);
      protocol_send(sendcfg_req_buf,k_cmd_light_revive_0x1160,&revive_pkt,k_light_revive_payload_len);
    }
  }
  g_light_fx_tick_a = g_light_fx_tick_a + 1;
  if (g_light_fx_tick_a == -1) {
    g_light_fx_tick_a = 1;
  }
  return;
}


