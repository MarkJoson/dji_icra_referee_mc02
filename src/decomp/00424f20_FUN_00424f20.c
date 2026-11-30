/* 00424f20 light_manager_blink_ir_recv_ch0 (was FUN_00424f20) */
/* color_word: active or dark color sent to channel 0 */

void light_manager_blink_ir_recv_ch0(void) __asm__("FUN_00424f20");
void light_manager_blink_ir_recv_ch0(void)

{
  int color_word;
  
  if ((g_light_fx_tick_main & 1) == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    color_word = g_light_active_color;
  }
  else {
    color_word = ((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8;
  }
  light_manager_send_solid_cmd_0x1154(1,color_word);
  if (1 < g_light_fx_tick_main) {
    g_light_effect_mask = g_light_effect_mask & 0xfeffffff;
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


