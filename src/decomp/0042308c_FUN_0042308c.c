/* 0042308c light_manager_show_lurk_team_ch3 (was FUN_0042308c) */
/* WARNING: Removing unreachable block (ram,0x004230c4) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between lurk color updates */

void light_manager_show_lurk_team_ch3(void) __asm__("FUN_0042308c");
void light_manager_show_lurk_team_ch3(void)

{
  ushort color_word_hi_saved;
  ushort color_word_masked;
  int robot_color;
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[271];
#define color_word (*( undefined4 * )( __frame + 0 ))
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c % k_light_blink_interval != 0) goto LAB_00423138;
  light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
  robot_color = sysparam_get_robotcolor();
  color_word_hi_saved = color_word._2_2_;
  color_word._2_2_ = color_word._2_2_ & 0xff;
  color_word_masked = color_word._2_2_;
  color_word = (uint)color_word._2_2_;
  if (lurk_state == '\x02') {
    if (robot_color == 2) {
LAB_00423110:
      color_word = CONCAT13(0xff,(uint3)color_word_masked);
    }
    else {
LAB_00423128:
      color_word._2_2_ = CONCAT11(0xff,(char)color_word_hi_saved);
      color_word = (uint)color_word._2_2_;
    }
  }
  else if (lurk_state == '\0') {
    if (robot_color == 2) goto LAB_00423128;
    goto LAB_00423110;
  }
  light_manager_send_color_cmd_6(sendcfg_req_buf,color_word);
LAB_00423138:
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}


