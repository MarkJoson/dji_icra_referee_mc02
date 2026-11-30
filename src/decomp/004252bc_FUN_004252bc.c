/* 004252bc light_manager_show_green_hp_bar_ch0 (was FUN_004252bc) */
void light_manager_show_green_hp_bar_ch0(void) __asm__("FUN_004252bc");
void light_manager_show_green_hp_bar_ch0(void)

{
  /* wave 2: hp_percent is the HP bar level; hp_value/max_hp are HP fetch scratch. */
  int hp_value;
  int max_hp;
  uint hp_percent;
  
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  hp_percent = 100;
  hp_value = GameState_GetMaxHP();
  if (0 < hp_value) {
    hp_value = GameState_GetCurHP();
    max_hp = GameState_GetMaxHP();
    if (max_hp == 0) {
      trap(0x1c00);
    }
    hp_percent = (hp_value * 100) / max_hp & 0xff;
    if (hp_percent == 0) {
      hp_value = GameState_GetCurHP();
      hp_percent = (uint)(0 < hp_value);
    }
  }
  light_manager_send_bar_level_cmd_0x1156(LIGHT_GREEN,hp_percent);
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


