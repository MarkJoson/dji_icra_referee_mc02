/* 00425874 light_manager_show_revive_progress_ch0 (was FUN_00425874) */
void light_manager_show_revive_progress_ch0(void) __asm__("FUN_00425874");
void light_manager_show_revive_progress_ch0(void)

{
  /* wave 2: progress_pct drives the revive bar; flash_* track the flash deadline math. */
  bool anim_was_other;
  uint now_ms;
  undefined4 flash_time_f;
  undefined4 progress_span_f;
  int now_ms_check;
  uint flash_deadline;
  ushort progress_pct;
  
  progress_pct = g_light_revive_progress;
  if (g_light_revive_progress_last != g_light_revive_progress) {
    g_light_shoot_flash_timestamp = get_systemtime_ms(1);
    g_light_revive_progress_last = g_light_revive_progress;
  }
  flash_deadline = g_light_shoot_flash_timestamp + 1000;
  now_ms = get_systemtime_ms(1);
  if (flash_deadline < now_ms) {
    if (g_light_revive_anim_state == '\0') {
      g_light_revive_anim_state = '\x02';
    }
  }
  else {
    anim_was_other = g_light_revive_anim_state != '\x03';
    g_light_revive_anim_state = '\x01';
    if (anim_was_other) {
      g_light_revive_anim_state = '\0';
    }
  }
  if (g_light_revive_anim_state == '\x01') {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
    g_light_revive_anim_state = '\0';
  }
  else {
    progress_pct = progress_pct & 0xff;
    if (g_light_revive_anim_state == '\x02') {
      light_manager_send_reset_cmd_0x1162(1);
      if (0x5f < progress_pct) {
        progress_pct = 0x5f;
      }
      light_manager_send_bar_level_cmd_0x1156(LIGHT_GREEN,progress_pct);
      g_light_revive_anim_state = '\x03';
    }
  }
  if (g_light_fx_tick_main == 0) {
    light_manager_send_reset_cmd_0x1162(1);
    light_manager_send_solid_cmd_0x1154(1,((uint)DAT_004498d6 | (uint)DAT_004498d5 << 8 | (uint)LIGHT_DARK << 0x10) << 8);
  }
  else if (g_light_revive_anim_state != '\x02') {
    if (g_light_shoot_flash_deadline == 0xffffffff) {
      flash_time_f = get_systemtime_ms(1);
      progress_pct = g_light_revive_progress;
      flash_time_f = __floatunsisf(flash_time_f);
      progress_span_f = __floatsisf(progress_pct);
      progress_span_f = __divsf3(progress_span_f,k_common_percent_scale_100);
      progress_span_f = __mulsf3(progress_span_f,k_light_scale_30);
      flash_time_f = __addsf3(flash_time_f,progress_span_f);
      g_light_shoot_flash_deadline = __fixunssfsi(flash_time_f);
      light_manager_send_charge_cmd_0x1157(LIGHT_GREEN,progress_pct & 0xff,1);
    }
    now_ms = g_light_shoot_flash_deadline;
    now_ms_check = get_systemtime_ms(1);
    if (now_ms < now_ms_check - 100U) {
      g_light_shoot_flash_deadline = 0xffffffff;
    }
  }
  g_light_fx_tick_main = g_light_fx_tick_main + 1;
  if (g_light_fx_tick_main == -1) {
    g_light_fx_tick_main = 1;
  }
  return;
}


