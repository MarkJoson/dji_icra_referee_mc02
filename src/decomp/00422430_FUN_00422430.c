/* 00422430 light_manager_blink_ir_recv_ch4 (was FUN_00422430) */
/* color_word: active or dark color sent to channel 4 */

void light_manager_blink_ir_recv_ch4(void) __asm__("FUN_00422430");
void light_manager_blink_ir_recv_ch4(void)

{
  int color_word;
  undefined1 sendcfg_req_buf [28];
  
  if ((g_light_fx_tick_d & 1) == 0) {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
    color_word = g_light_active_color;
  }
  else {
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,0);
    color_word = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,1,1);
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
    protocol_sendcfg_receiver(sendcfg_req_buf,3,0,2);
  }
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,color_word,2);
  if (1 < g_light_fx_tick_d) {
    g_light_effect_mask = g_light_effect_mask & 0xfeffffff;
  }
  g_light_fx_tick_d = g_light_fx_tick_d + 1;
  if (g_light_fx_tick_d == -1) {
    g_light_fx_tick_d = 1;
  }
  return;
}


