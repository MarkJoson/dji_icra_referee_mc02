/* 004226f0 light_manager_flash_dim_team_ch4 (was FUN_004226f0) */
/* color_word: dimmed team color; sendcfg_req_buf: command scratch */

void light_manager_flash_dim_team_ch4(void) __asm__("FUN_004226f0");
void light_manager_flash_dim_team_ch4(void)

{
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[16];
#define color_word (*( undefined4 * )( __frame + 0 ))
  if (g_light_fx_tick_d < 3) {
    color_word = CONCAT13(g_light_active_color._0_1_ >> 4,
                        CONCAT12(g_light_active_color._1_1_ >> 4,
                                 CONCAT11(g_light_active_color._2_1_ >> 4,(undefined1)color_word)));
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,1);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,
                 ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8,1);
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}


