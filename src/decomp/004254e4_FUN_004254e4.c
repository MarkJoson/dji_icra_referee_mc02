/* 004254e4 light_manager_show_hp_bar_charge_ch0 (was FUN_004254e4) */
void light_manager_show_hp_bar_charge_ch0(void) __asm__("FUN_004254e4");
void light_manager_show_hp_bar_charge_ch0(void)

{
  /* wave 2: hp_percent drives the HP bar; flash_* track the HP flash deadline math. */
  uint flash_deadline;
  int hp_value;
  int max_hp;
  undefined4 flash_time_f;
  undefined4 flash_span_f;
  uint now_ms;
  uint hp_percent;
  
  hp_value = GameState_GetMaxHP();
  hp_percent = 100;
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
  flash_deadline = g_light_hp_flash_deadline;
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
  }
  else {
    if (g_light_fx_tick_main < 0x15) goto LAB_00425834;
    if ((hp_percent <= g_light_hp_percent_last) || (g_light_hp_flash_deadline != 0xffffffff)) {
      if ((hp_percent < g_light_hp_percent_last) && (g_light_hp_flash_deadline == 0xffffffff)) {
        light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
        g_light_hp_percent_last = hp_percent;
        flash_time_f = get_systemtime_ms(1);
        flash_time_f = __floatunsisf(flash_time_f);
        flash_span_f = __floatunsisf(g_light_hp_percent_last);
        flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_time_f = __addsf3(flash_time_f,flash_span_f);
        g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
      }
      else if ((((hp_percent <= g_light_hp_percent_last) || (now_ms = get_systemtime_ms(1), flash_deadline <= now_ms)) &&
               (flash_deadline = g_light_hp_flash_deadline, hp_percent < g_light_hp_percent_last)) &&
              (now_ms = get_systemtime_ms(1), now_ms < flash_deadline)) {
        light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
        g_light_hp_percent_last = hp_percent;
        flash_time_f = get_systemtime_ms(1);
        flash_time_f = __floatunsisf(flash_time_f);
        flash_span_f = __floatunsisf(g_light_hp_percent_last);
        flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
        flash_time_f = __addsf3(flash_time_f,flash_span_f);
        g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
        light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
      }
    }
    else {
      light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,hp_percent,0x1e);
      g_light_hp_percent_last = hp_percent;
      flash_time_f = get_systemtime_ms(1);
      flash_time_f = __floatunsisf(flash_time_f);
      flash_span_f = __floatunsisf(g_light_hp_percent_last);
      flash_span_f = __divsf3(flash_span_f,k_common_percent_scale_100);
      flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
      flash_span_f = __mulsf3(flash_span_f,k_light_scale_30);
      flash_time_f = __addsf3(flash_time_f,flash_span_f);
      g_light_hp_flash_deadline = __fixunssfsi(flash_time_f);
    }
    flash_deadline = g_light_hp_flash_deadline;
    hp_value = get_systemtime_ms(1);
    if (flash_deadline < hp_value - 100U) {
      light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
      g_light_hp_flash_deadline = 0xffffffff;
      goto LAB_00425834;
    }
    if ((g_light_hp_percent_last != hp_percent) || (g_light_hp_flash_deadline != 0xffffffff)) {
      g_light_hp_update_debounce = 0;
      goto LAB_00425834;
    }
    g_light_hp_update_debounce = g_light_hp_update_debounce + 1;
    if (g_light_hp_update_debounce < 10) goto LAB_00425834;
  }
  light_manager_send_bar_level_cmd_0x1156(g_light_active_color,hp_percent);
LAB_00425834:
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


