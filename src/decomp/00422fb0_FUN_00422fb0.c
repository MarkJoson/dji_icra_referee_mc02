/* 00422fb0 light_manager_blink_team_white_ch3 (was FUN_00422fb0) */
/* WARNING: Removing unreachable block (ram,0x00422fe8) */

/* file-local light constant */
#define k_light_blink_interval 10 /* effect ticks between blink updates */

void light_manager_blink_team_white_ch3(void) __asm__("FUN_00422fb0");
void light_manager_blink_team_white_ch3(void)

{
  ushort color_word_hi_saved;
  ushort color_word_masked;
  int robot_color;
  undefined1 sendcfg_req_buf [24];
  unsigned char __pad16[16]; unsigned char __frame[271];
#define color_word (*( undefined4 * )( __frame + 0 ))
  protocol_sendcfg_receiver(sendcfg_req_buf,2,7,0x1f);
  if (g_light_fx_tick_c % k_light_blink_interval == 0) {
    light_manager_send_color_cmd_0x2b(sendcfg_req_buf,g_light_active_color,0);
    robot_color = sysparam_get_robotcolor();
    color_word_hi_saved = color_word._2_2_;
    color_word._2_2_ = color_word._2_2_ & 0xff;
    color_word_masked = color_word._2_2_;
    color_word = (uint)color_word._2_2_;
    if (g_light_color_blink_toggle == '\0') {
      g_light_color_blink_toggle = '\x01';
    }
    else {
      if (robot_color == 2) {
        color_word._2_2_ = CONCAT11(0xff,(char)color_word_hi_saved);
        color_word = (uint)color_word._2_2_;
      }
      else {
        color_word = CONCAT13(0xff,(uint3)color_word_masked);
      }
      g_light_color_blink_toggle = '\0';
    }
    light_manager_send_color_cmd_6(sendcfg_req_buf,color_word);
  }
  g_light_fx_tick_c = g_light_fx_tick_c + 1;
  if (g_light_fx_tick_c == -1) {
    g_light_fx_tick_c = 1;
  }
  return;
}


